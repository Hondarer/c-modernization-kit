$ErrorActionPreference = 'Stop'
$scriptPath = Join-Path $PSScriptRoot '..\bin_internal\Start-VSCode-With-Env.ps1'
$tokens = $null
$errors = $null
$ast = [System.Management.Automation.Language.Parser]::ParseFile($scriptPath, [ref]$tokens, [ref]$errors)
if ($errors.Count) { throw "Cannot parse $scriptPath" }
foreach ($name in @('Find-GitBinaryPaths', 'Add-GitPathEntries')) {
    $function = $ast.Find({ param($node) $node -is [System.Management.Automation.Language.FunctionDefinitionAst] -and $node.Name -eq $name }, $true)
    if (-not $function) { throw "$name not found" }
    Invoke-Expression $function.Extent.Text
}

$root = Join-Path ([System.IO.Path]::GetTempPath()) ([System.Guid]::NewGuid().ToString())
try {
    New-Item -ItemType Directory -Path $root | Out-Null
    if (Find-GitBinaryPaths $root) { throw 'Empty installation must be rejected' }
    foreach ($dir in @('bin', 'usr\bin', 'mingw64\bin', 'ucrt64\bin')) {
        New-Item -ItemType Directory -Path (Join-Path $root $dir) -Force | Out-Null
    }
    New-Item -ItemType File -Path (Join-Path $root 'mingw64\bin\git.exe') | Out-Null
    if (Find-GitBinaryPaths $root) { throw 'Installation without bash must be rejected' }
    New-Item -ItemType File -Path (Join-Path $root 'usr\bin\bash.exe') | Out-Null
    if (Find-GitBinaryPaths $root) { throw 'Installation without bin\bash.exe must be rejected' }
    New-Item -ItemType File -Path (Join-Path $root 'bin\bash.exe') | Out-Null
    $paths = Find-GitBinaryPaths $root
    if ($paths.Bin -ne (Join-Path $root 'mingw64\bin')) { throw 'Legacy layout was not selected' }
    New-Item -ItemType File -Path (Join-Path $root 'ucrt64\bin\git.exe') | Out-Null
    $paths = Find-GitBinaryPaths $root
    if ($paths.Bin -ne (Join-Path $root 'ucrt64\bin')) { throw 'UCRT layout was not selected' }
    Remove-Item -LiteralPath (Join-Path $root 'mingw64\bin\git.exe')
    $paths = Find-GitBinaryPaths $root
    if ($paths.Bin -ne (Join-Path $root 'ucrt64\bin') -or $paths.Usr -ne (Join-Path $root 'usr\bin')) { throw 'UCRT layout was not resolved' }
    if ($paths.Command -ne (Join-Path $root 'bin')) { throw 'Git bin was not resolved' }
    Write-Host 'Git layout checks passed.'

    # Windows 標準のコマンドと WSL の bash を模したディレクトリ
    $system = Join-Path $root 'system32'
    $apps = Join-Path $root 'WindowsApps'
    foreach ($file in @("$system\tar.exe", "$apps\bash.exe", "$($paths.Usr)\tar.exe")) {
        New-Item -ItemType File -Path $file -Force | Out-Null
    }
    $command = $paths.Command
    $tail = "$($paths.Bin);$($paths.Usr)"
    $cases = @(
        @{ Name = 'Git bin is missing'; Path = "$system;$apps"; Expected = "$command;$system;$apps;$tail" }
        @{ Name = 'Git bin is last'; Path = "$system;$apps;$command"; Expected = "$command;$system;$apps;$tail" }
        @{ Name = 'Git bin is repeated in other forms'; Path = "$system;$($command.ToUpperInvariant())\;$apps;$command"; Expected = "$command;$system;$apps;$tail" }
        @{ Name = 'Other directories keep their positions'; Path = "$system;$($paths.Usr)\;$apps"; Expected = "$command;$system;$($paths.Usr)\;$apps;$($paths.Bin)" }
        @{ Name = 'Empty entries are ignored'; Path = "$system;;$apps;"; Expected = "$command;$system;$apps;$tail" }
    )
    $originalPath = $env:PATH
    try {
        foreach ($case in $cases) {
            $actual = Add-GitPathEntries -PathValue $case.Path -GitPaths $paths
            if ($actual -cne $case.Expected) { throw "$($case.Name): expected $($case.Expected), actual $actual" }
            if ((Add-GitPathEntries -PathValue $actual -GitPaths $paths) -cne $actual) { throw "$($case.Name): the second call changed PATH" }
            $env:PATH = $actual
            if ((Get-Command bash.exe).Source -ne (Join-Path $command 'bash.exe')) { throw "$($case.Name): Git bash was not selected" }
            if ((Get-Command tar.exe).Source -ne (Join-Path $system 'tar.exe')) { throw "$($case.Name): Windows tar was not selected" }
        }
    } finally {
        $env:PATH = $originalPath
    }
    Write-Host 'Git PATH checks passed.'
} finally {
    if (Test-Path -LiteralPath $root) { Remove-Item -LiteralPath $root -Recurse -Force }
}
