; ModuleID = 'sanity1.ll'
source_filename = "sanity1.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

@stdin = external global ptr, align 8

; Function Attrs: noinline nounwind uwtable
define dso_local i32 @main() #0 !dbg !10 {
entry:
  %retval = alloca i32, align 4
  %input = alloca [65536 x i8], align 16
  %x = alloca i32, align 4
  %y = alloca i32, align 4
  %z = alloca i32, align 4
  store i32 0, ptr %retval, align 4
  tail call void @llvm.dbg.declare(metadata ptr %input, metadata !15, metadata !DIExpression()), !dbg !20
  call void @__coverage__(i32 5, i32 9)
  %arraydecay = getelementptr inbounds [65536 x i8], ptr %input, i64 0, i64 0, !dbg !21
  call void @__coverage__(i32 5, i32 31)
  %0 = load ptr, ptr @stdin, align 8, !dbg !22
  call void @__coverage__(i32 5, i32 3)
  %call = call ptr @fgets(ptr noundef %arraydecay, i32 noundef 65536, ptr noundef %0), !dbg !23
  tail call void @llvm.dbg.declare(metadata ptr %x, metadata !24, metadata !DIExpression()), !dbg !25
  call void @__coverage__(i32 6, i32 7)
  store i32 0, ptr %x, align 4, !dbg !25
  tail call void @llvm.dbg.declare(metadata ptr %y, metadata !26, metadata !DIExpression()), !dbg !27
  call void @__coverage__(i32 7, i32 7)
  store i32 2, ptr %y, align 4, !dbg !27
  tail call void @llvm.dbg.declare(metadata ptr %z, metadata !28, metadata !DIExpression()), !dbg !29
  call void @__coverage__(i32 8, i32 11)
  %1 = load i32, ptr %y, align 4, !dbg !30
  call void @__coverage__(i32 8, i32 15)
  %2 = load i32, ptr %x, align 4, !dbg !31
  call void @__sanitize__(i32 %2, i32 8, i32 13)
  call void @__coverage__(i32 8, i32 13)
  %div = sdiv i32 %1, %2, !dbg !32
  call void @__coverage__(i32 8, i32 7)
  store i32 %div, ptr %z, align 4, !dbg !29
  call void @__coverage__(i32 9, i32 3)
  ret i32 0, !dbg !33
}

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare void @llvm.dbg.declare(metadata, metadata, metadata) #1

declare ptr @fgets(ptr noundef, i32 noundef, ptr noundef) #2

declare void @__coverage__(i32, i32)

declare void @__sanitize__(i32, i32, i32)

attributes #0 = { noinline nounwind uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #2 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!2, !3, !4, !5, !6, !7, !8}
!llvm.ident = !{!9}

!0 = distinct !DICompileUnit(language: DW_LANG_C11, file: !1, producer: "Ubuntu clang version 19.0.0 (++20240301064251+dd426fa5f931-1~exp1~20240301184412.1845)", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, splitDebugInlining: false, nameTableKind: None)
!1 = !DIFile(filename: "sanity1.c", directory: "/lab3/test", checksumkind: CSK_MD5, checksum: "d67f12d54824f8b40e22307ad47e0f8d")
!2 = !{i32 7, !"Dwarf Version", i32 5}
!3 = !{i32 2, !"Debug Info Version", i32 3}
!4 = !{i32 1, !"wchar_size", i32 4}
!5 = !{i32 8, !"PIC Level", i32 2}
!6 = !{i32 7, !"PIE Level", i32 2}
!7 = !{i32 7, !"uwtable", i32 2}
!8 = !{i32 7, !"frame-pointer", i32 2}
!9 = !{!"Ubuntu clang version 19.0.0 (++20240301064251+dd426fa5f931-1~exp1~20240301184412.1845)"}
!10 = distinct !DISubprogram(name: "main", scope: !1, file: !1, line: 3, type: !11, scopeLine: 3, spFlags: DISPFlagDefinition, unit: !0, retainedNodes: !14)
!11 = !DISubroutineType(types: !12)
!12 = !{!13}
!13 = !DIBasicType(name: "int", size: 32, encoding: DW_ATE_signed)
!14 = !{}
!15 = !DILocalVariable(name: "input", scope: !10, file: !1, line: 4, type: !16)
!16 = !DICompositeType(tag: DW_TAG_array_type, baseType: !17, size: 524288, elements: !18)
!17 = !DIBasicType(name: "char", size: 8, encoding: DW_ATE_signed_char)
!18 = !{!19}
!19 = !DISubrange(count: 65536)
!20 = !DILocation(line: 4, column: 8, scope: !10)
!21 = !DILocation(line: 5, column: 9, scope: !10)
!22 = !DILocation(line: 5, column: 31, scope: !10)
!23 = !DILocation(line: 5, column: 3, scope: !10)
!24 = !DILocalVariable(name: "x", scope: !10, file: !1, line: 6, type: !13)
!25 = !DILocation(line: 6, column: 7, scope: !10)
!26 = !DILocalVariable(name: "y", scope: !10, file: !1, line: 7, type: !13)
!27 = !DILocation(line: 7, column: 7, scope: !10)
!28 = !DILocalVariable(name: "z", scope: !10, file: !1, line: 8, type: !13)
!29 = !DILocation(line: 8, column: 7, scope: !10)
!30 = !DILocation(line: 8, column: 11, scope: !10)
!31 = !DILocation(line: 8, column: 15, scope: !10)
!32 = !DILocation(line: 8, column: 13, scope: !10)
!33 = !DILocation(line: 9, column: 3, scope: !10)
