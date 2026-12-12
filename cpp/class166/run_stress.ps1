$ErrorActionPreference = 'Stop'
$env:TEMP = 'C:\Users\16581\Desktop\deeoseek\toolchain\tmp'
$env:TMP = $env:TEMP
$dir = 'C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class166'
$bin = Join-Path $dir 'bin'
$tmp = Join-Path $env:TEMP 'stress'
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
$seeds = 100
$total = 0
$bad = 0
$timeout = 0

$inF = Join-Path $tmp 'in.txt'
$o1 = Join-Path $tmp 'o1.txt'
$ob = Join-Path $tmp 'ob.txt'

function Norm([string]$s) { return ($s -replace "`r`n", "`n").TrimEnd("`n") }

function RunExe([string]$exe, [string]$inFile, [string]$outFile, [string[]]$argList) {
    if ($argList) {
        $p = Start-Process -FilePath $exe -ArgumentList $argList -NoNewWindow -PassThru -RedirectStandardOutput $outFile
    } else {
        $p = Start-Process -FilePath $exe -RedirectStandardInput $inFile -RedirectStandardOutput $outFile -NoNewWindow -PassThru
    }
    if (-not $p.WaitForExit(20000)) {
        try { $p.Kill() } catch {}
        return $null
    }
    return [IO.File]::ReadAllText($outFile)
}

foreach ($prob in 1..7) {
    for ($s = 1; $s -le $seeds; $s++) {
        $null = RunExe "$bin\tests.exe" $null $ob @('gen', "$prob", "$s", $inF)
        $brute = RunExe "$bin\tests.exe" $null $ob @('brute', "$prob", $inF)
        if ($null -eq $brute) { Write-Output "TIMEOUT brute prob=$prob seed=$s"; $timeout++; continue }
        foreach ($ver in 1, 2) {
            $exe = Join-Path $bin ($names[$prob] + $ver + '.exe')
            $got = RunExe $exe $inF $o1 $null
            if ($null -eq $got) { Write-Output "TIMEOUT prob=$prob seed=$s ver=$ver"; $timeout++; continue }
            $total++
            if ((Norm $got) -cne (Norm $brute)) {
                $bad++
                Write-Output "MISMATCH prob=$prob seed=$s ver=$ver"
                Write-Output "--- input ---"
                Write-Output ([IO.File]::ReadAllText($inF))
                Write-Output "--- got ---"
                Write-Output $got
                Write-Output "--- brute ---"
                Write-Output $brute
                if ($bad -ge 3) { Write-Output "stop after 3 mismatches"; exit 1 }
            }
        }
    }
    Write-Output "prob=$prob done (cases=$total mismatches=$bad timeouts=$timeout)"
}
Write-Output "stress: cases=$total mismatches=$bad timeouts=$timeout"