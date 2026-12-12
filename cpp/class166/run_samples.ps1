$ErrorActionPreference = 'Stop'
$dir = 'C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class166'
$bin = Join-Path $dir 'bin'
$smp = Join-Path $dir 'samples'
$tmpOut = Join-Path $env:TEMP 'run_out.txt'
$pass = 0
$fail = 0

function Check([string]$exe, [string]$inFile, [string]$expFile) {
    $name = [IO.Path]::GetFileNameWithoutExtension($exe)
    $inn = [IO.Path]::GetFileName($inFile)
    if (Test-Path $tmpOut) { Remove-Item $tmpOut -Force }
    cmd /c "`"$exe`" < `"$inFile`" > `"$tmpOut`""
    $code = $LASTEXITCODE
    $got = ''
    if (Test-Path $tmpOut) { $got = [IO.File]::ReadAllText($tmpOut) }
    $exp = [IO.File]::ReadAllText($expFile)
    $norm = { param($s) ($s -replace "`r`n", "`n").TrimEnd("`n") }
    $a = & $norm $got
    $b = & $norm $exp
    if ($code -eq 0 -and $a -ceq $b) {
        Write-Output "PASS $name  <- $inn"
        $script:pass++
    } else {
        Write-Output "FAIL $name  <- $inn  (exit=$code)"
        Write-Output "  got: $($a -replace "`n", ' | ')"
        Write-Output "  exp: $($b -replace "`n", ' | ')"
        $script:fail++
    }
}

# 洛谷 / Codeforces 官方样例
Check "$bin\Code02_CheckBipartiteGraph1.exe" "$smp\P5787.1.in" "$smp\P5787.1.out"
Check "$bin\Code02_CheckBipartiteGraph2.exe" "$smp\P5787.1.in" "$smp\P5787.1.out"
Check "$bin\Code03_MinimumMexTree1.exe" "$smp\P5631.1.in" "$smp\P5631.1.out"
Check "$bin\Code03_MinimumMexTree2.exe" "$smp\P5631.1.in" "$smp\P5631.1.out"
foreach ($i in 1..5) {
    Check "$bin\Code04_UniqueOccurrences1.exe" "$smp\CF1681F.$i.in" "$smp\CF1681F.$i.out"
    Check "$bin\Code04_UniqueOccurrences2.exe" "$smp\CF1681F.$i.in" "$smp\CF1681F.$i.out"
}
Check "$bin\Code05_GreatIntegration1.exe" "$smp\P4219.1.in" "$smp\P4219.1.out"
Check "$bin\Code05_GreatIntegration2.exe" "$smp\P4219.1.in" "$smp\P4219.1.out"
Check "$bin\Code06_ConnectedGraph1.exe" "$smp\P5227.1.in" "$smp\P5227.1.out"
Check "$bin\Code06_ConnectedGraph2.exe" "$smp\P5227.1.in" "$smp\P5227.1.out"
Check "$bin\Code07_PaintingEdges1.exe" "$smp\CF576E.1.in" "$smp\CF576E.1.out"
Check "$bin\Code07_PaintingEdges2.exe" "$smp\CF576E.1.in" "$smp\CF576E.1.out"

Write-Output "samples: pass=$pass fail=$fail"
