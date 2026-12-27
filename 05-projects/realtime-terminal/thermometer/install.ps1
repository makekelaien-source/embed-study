param([switch]$UpgradeLegacy)
$ErrorActionPreference="Stop"
Set-Location $PSScriptRoot
$dir=Join-Path $env:LOCALAPPDATA TerminalThermo
New-Item -ItemType Directory -Force $dir | Out-Null
New-Item -ItemType Directory -Force build | Out-Null
$exe=Join-Path $dir TerminalThermo.exe
& "$env:WINDIR/Microsoft.NET/Framework64/v4.0.30319/csc.exe" /nologo /target:winexe /optimize+ /out:build/TerminalThermo.exe /reference:System.Windows.Forms.dll /reference:System.Drawing.dll Monitor.cs Design.cs
if ($LASTEXITCODE) {throw "compile"}
$running=Get-Process -Name TerminalThermo -ErrorAction SilentlyContinue | Where-Object {$_.Path -eq $exe -and $_.SessionId -eq (Get-Process -Id $PID).SessionId}
if ($running) {
    try {
        $signal=[Threading.EventWaitHandle]::OpenExisting('Local\ZBXTempStop')
        [void]$signal.Set()
        $signal.Dispose()
    } catch {
        if(!$UpgradeLegacy){throw "Exit the older monitor from its tray icon first."}
        $running | Stop-Process
    }
    foreach($proc in $running){if(!$proc.WaitForExit(4000)){throw "Monitor still running"}}
}
if(Test-Path $exe){Copy-Item -LiteralPath $exe -Destination "$exe.previous" -Force}
Copy-Item -LiteralPath build/TerminalThermo.exe -Destination $exe -Force
New-ItemProperty -Path 'HKCU:/Software/Microsoft/Windows/CurrentVersion/Run' -Name TerminalThermo -PropertyType String -Value ('"'+$exe+'" --watch') -Force | Out-Null
Start-Process -FilePath $exe -ArgumentList '--watch' -WindowStyle Hidden -PassThru
