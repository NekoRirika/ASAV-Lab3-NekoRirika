/**
 * @file Fuzzer.cpp
 * @brief Main driver for Fuzzer.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <set>
#include <vector>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include "Utils.h"

#define ARG_EXIST_CHECK(Name, Arg)                                             \
  {                                                                            \
    struct stat Buffer;                                                        \
    if (stat(Arg, &Buffer)) {                                                  \
      fprintf(stderr, "%s not found\n", Arg);                                  \
      return 1;                                                                \
    }                                                                          \
  }                                                                            \
  std::string Name(Arg);

typedef std::string MutationFn(std::string);

struct RunInfo {
  bool Passed;
  MutationFn *Mutation;
  std::string Input, MutatedInput;
};

/* ---------- 全局状态 ---------- */
std::vector<std::string> SeedInputs;
std::vector<std::string> PrevCoverageState;
std::vector<std::string> CoverageState;
int MutationState = 0;
int StrategyState = 0;

/* ---------- 覆盖行数简易统计 ---------- */
static std::set<std::string> g_curCov;   // 当前运行覆盖
static int g_lastInterestingLines = 0;   // 上次“有趣”时的行数

/* ---------- 种子池管理 ---------- */
static size_t g_selectIdx = 0;           // 轮询下标

/* ---------- 策略调度 ---------- */
static int stratRoundRobin = 0;          // 轮询指针
static int stratHits = 0;                // 当前策略连击剩余次数
static int stratConsecInteresting = 0;   // 连续“有趣”计数

/* ---------- 7 个突变函数 ---------- */
std::string mutation_0(std::string s) { return s; } // 空突变

std::string mutation_1(std::string s) {             // 单字节随机替换
  if (s.empty()) return s;
  size_t pos = rand() % s.size();
  s[pos] = (char)(rand() & 0xFF);
  return s;
}

std::string mutation_2(std::string s) {             // 相邻交换
  if (s.size() < 2) return s;
  size_t pos = rand() % (s.size() - 1);
  std::swap(s[pos], s[pos + 1]);
  return s;
}

std::string mutation_3(std::string s) {             // 单字节删除
  if (s.empty()) return s;
  size_t pos = rand() % s.size();
  s.erase(pos, 1);
  return s;
}

std::string mutation_4(std::string s) {             // 单字节插入
  size_t pos = rand() % (s.size() + 1);
  char c = (char)(rand() & 0xFF);
  s.insert(pos, 1, c);
  return s;
}

std::string mutation_5(std::string s) {             // 整串翻倍
  return s + s;
}

std::string mutation_6(std::string s) {             // 随机段翻转
  if (s.size() < 2) return s;
  size_t l = rand() % s.size();
  size_t r = rand() % s.size();
  if (l > r) std::swap(l, r);
  std::reverse(s.begin() + l, s.begin() + r + 1);
  return s;
}

std::vector<MutationFn *> MutationFns = {
    mutation_0, mutation_1, mutation_2, mutation_3, mutation_4, mutation_5, mutation_6
};

/* ---------- 种子选择 ---------- */
std::string selectInput(RunInfo) {
  if (SeedInputs.empty()) return "";
  // 轮询 + 随机扰动
  size_t idx = (g_selectIdx + rand() % 3) % SeedInputs.size();
  g_selectIdx = (g_selectIdx + 1) % SeedInputs.size();
  return SeedInputs[idx];
}

/* ---------- 策略选择 ---------- */
MutationFn *selectMutationFn(RunInfo &) {
  if (stratHits > 0) {              // 连击模式
    stratHits--;
    return MutationFns[stratRoundRobin % MutationFns.size()];
  }
  // 轮询
  stratRoundRobin++;
  return MutationFns[stratRoundRobin % MutationFns.size()];
}

/* ---------- 反馈 ---------- */
void feedBack(std::string &Target, RunInfo &Info) {
  std::vector<std::string> raw;
  readCoverageFile(Target, raw);
  PrevCoverageState = CoverageState;
  CoverageState = raw;

  g_curCov.clear();
  for (auto &L : raw) g_curCov.insert(L);
  int linesNow = (int)g_curCov.size();

  bool interesting = false;
  if (linesNow > g_lastInterestingLines) {
    interesting = true;
    g_lastInterestingLines = linesNow;
  }

  if (interesting) {
    // 把原种子和突变后种子都放回池子
    SeedInputs.push_back(Info.Input);
    SeedInputs.push_back(Info.MutatedInput);

    // 策略奖励：连续 3 次有趣就“连击”10 次
    stratConsecInteresting++;
    if (stratConsecInteresting >= 3) {
      stratHits = 10;
      stratConsecInteresting = 0;
    }
  } else {
    stratConsecInteresting = 0;
  }
}

int Freq = 1000;
int Count = 0;
int PassCount = 0;

bool test(std::string &Target, std::string &Input, std::string &OutDir) {
  const std::string CoveragePath = Target + ".cov";
  std::remove(CoveragePath.c_str());
  ++Count;
  const int ReturnCode = runTarget(Target, Input);
  if (ReturnCode == 127) {
    fprintf(stderr, "%s not found\n", Target.c_str());
    exit(1);
  }
  static int crashCnt = 0;
  if (ReturnCode != 0) {
    storeCrashingInput(Input, OutDir);
    crashCnt++;
    fprintf(stderr, "\e[A\rTried %d inputs, %d crashes found\n", Count, crashCnt);
    return false;
  }
  fprintf(stderr, "\e[A\rTried %d inputs, %d crashes found\n", Count, crashCnt);
  if (PassCount++ % Freq == 0) storePassingInput(Input, OutDir);
  return true;
}

void fuzz(std::string Target, std::string OutDir) {
  RunInfo Info;
  while (true) {
    std::string Input = selectInput(Info);
    Info = RunInfo();
    Info.Input = Input;
    Info.Mutation = selectMutationFn(Info);
    Info.MutatedInput = Info.Mutation(Info.Input);
    Info.Passed = test(Target, Info.MutatedInput, OutDir);
    feedBack(Target, Info);
  }
}

int main(int argc, char **argv) {
  if (argc < 4) {
    printf("usage %s [target] [seed input dir] [output dir] [frequency (optional)] [seed (optional)]\n", argv[0]);
    return 1;
  }
  ARG_EXIST_CHECK(Target, argv[1]);
  ARG_EXIST_CHECK(SeedInputDir, argv[2]);
  ARG_EXIST_CHECK(OutDir, argv[3]);
  if (argc >= 5) Freq = strtol(argv[4], NULL, 10);
  int RandomSeed = argc > 5 ? strtol(argv[5], NULL, 10) : (int)time(NULL);
  srand(RandomSeed);
  storeSeed(OutDir, RandomSeed);
  initialize(OutDir);
  if (readSeedInputs(SeedInputs, SeedInputDir)) {
    fprintf(stderr, "Cannot read seed input directory\n");
    return 1;
  }
  fprintf(stderr, "Fuzzing %s...\n\n", Target.c_str());
  fuzz(Target, OutDir);
  return 0;
}