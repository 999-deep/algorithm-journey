$ErrorActionPreference = 'Stop'
$env:TEMP = 'C:\Users\16581\Desktop\deeoseek\toolchain\tmp'
$env:TMP = $env:TEMP
$dir = 'C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class166'
$bin = Join-Path $dir 'bin'
$tmp = Join-Path $env:TEMP 'big'
New-Item -ItemType Directory -Force -Path $tmp | Out-Null

$names = @{
    1 = 'Code01_SegmentTreeDivideConquer'
    2 = 'Code02_CheckBipartiteGraph'
    3 = 'Code03_MinimumMexTree'
    4 = 'Code04_UniqueOccurrences'
    5 = 'Code05_GreatIntegration'
    6 = 'Code06_ConnectedGraph'
    7 = 'Code07_PaintingEdges'
}

function RunTime([string]$exe, [string]$inFile, [string]$outFile) {
    $sw = [Diagnostics.Stopwatch]::StartNew()
    $p = Start-Process -FilePath $exe -RedirectStandardInput $inFile -RedirectStandardOutput $outFile -NoNewWindow -PassThru
    if (-not $p.WaitForExit(120000)) { try { $p.Kill() } catch {}; $sw.Stop(); return @($null, $sw.ElapsedMilliseconds) }
    $sw.Stop()
    return @([IO.File]::ReadAllText($outFile), $sw.ElapsedMilliseconds)
}

foreach ($prob in 1..7) {
    $inF = "$tmp\big$prob.txt"
    $sw = [Diagnostics.Stopwatch]::StartNew()
    $null = Start-Process -FilePath "$bin\biggen.exe" -ArgumentList @("$prob", '7', $inF) -NoNewWindow -Wait -PassThru
    $sw.Stop()
    $size = [Math]::Round((Get-Item $inF).Length / 1MB, 2)
    Write-Output "prob=$prob input=${size}MB gen=$($sw.ElapsedMilliseconds)ms"
    $r1 = RunTime "$bin\$($names[$prob])1.exe" $inF "$tmp\o${prob}_1.txt"
    $r2 = RunTime "$bin\$($names[$prob])2.exe" $inF "$tmp\o${prob}_2.txt"
    if ($null -eq $r1[0] -or $null -eq $r2[0]) {
        Write-Output "  TIMEOUT v1=$($r1[0] -eq $null) v2=$($r2[0] -eq $null)"
        continue
    }
    $a = ($r1[0] -replace "`r`n", "`n").TrimEnd("`n")
    $b = ($r2[0] -replace "`r`n", "`n").TrimEnd("`n")
    $same = 'SAME'
    if ($a -cne $b) { $same = 'DIFF' }
    $head = ($a -split "`n")[0]
    Write-Output "  v1=$($r1[1])ms  v2=$($r2[1])ms  $same  ans_head=$head  outbytes=$((Get-Item "$tmp\o${prob}_1.txt").Length)"
}