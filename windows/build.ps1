# Run in a dedicated, short-lived PowerShell process. No installation or registry changes.
$ErrorActionPreference = 'Stop'
$root = Join-Path $env:TEMP ('ISD-VC9-' + [Guid]::NewGuid().ToString('N'))
$kit = Join-Path $root 'kit'
$vc = "$kit\vc9\bin"
$stage = Join-Path $root 'work'
$drive = Join-Path $stage 'drive'
$parent = 'e:\なおき\ゲーム部屋'
$project = "$parent\★Illusion"
$output = Join-Path $PSScriptRoot 'results.zip'
$dest = Join-Path $root 'results'
$mapped = $false

function Test-InputManifest {
    $count = 0
    foreach ($line in [IO.File]::ReadAllLines("$root\manifest.sha256")) {
        $file = Join-Path $root $line.Substring(66)
        if ([Capture]::Digest($file) -ne $line.Substring(0,64)) { throw "Changed input $file" }
        $count++
    }
    Write-Host "Verified $count input files"
}

function Save-ProjectList([string]$name) {
    $rows = @(foreach ($file in $files) {
        $hash = [Capture]::Digest($file.FullName)
        $hash + '  ' + $file.FullName.Substring($project.Length + 1).Replace('\','/')
    })
    [IO.File]::WriteAllLines("$dest\$name.sha256", $rows, (New-Object Text.UTF8Encoding($false)))
}

if (Test-Path $output) { throw 'Keep the old results.zip and use a fresh output directory' }
if ([Environment]::GetLogicalDrives() -contains 'E:\') { throw 'E: must be unused for the recorded PDB path' }
Add-Type -AssemblyName System.IO.Compression.FileSystem
Add-Type -Path "$PSScriptRoot\Capture.cs"
[IO.Compression.ZipFile]::ExtractToDirectory("$PSScriptRoot\input.zip", $root)
Write-Host "Private build directory $root"
try {
    Test-InputManifest
    [void][IO.Directory]::CreateDirectory("$dest\link")
    [void][IO.Directory]::CreateDirectory($drive)
    Copy-Item "$root\manifest.sha256" "$dest\inputs.sha256"
    foreach ($f in @('vcbuild.exe.config','vcbuild.dll.2.config','VCProjectEngine.dll.2.config','VCProject.dll.2.config','VCBuildHelper.exe.2.config')) {
        Copy-Item "$PSScriptRoot\sxs.config" "$vc\$f"
    }
    & subst.exe E: $drive
    if ($LASTEXITCODE) { throw 'subst failed' }
    $mapped = $true
    [void][IO.Directory]::CreateDirectory($parent)
    [IO.Compression.ZipFile]::ExtractToDirectory("$root\solution.zip", $parent)
    Copy-Item "$parent\order.txt" 'E:\order.txt'
    $files = Get-ChildItem $project -File -Recurse | Sort-Object FullName
    if ($files.Count -ne 45 -or ($files | Where-Object { $_.Extension -in @('.exe','.dll','.pdb','.obj','.map','.res','.idb') }).Count) {
        throw 'Invalid contents of the input project'
    }
    Save-ProjectList 'source'
    $env:Path = "$vc;$kit\sdk\bin;$env:Path"
    $env:INCLUDE = "$kit\vc9\include;$kit\sdk\include"
    $env:LIB = "$kit\sdk\lib;$kit\vc9\lib"
    $env:VCInstallDir = "$kit\vc9\"
    $env:VSInstallDir = "$kit\"
    $env:WindowsSdkDir = "$kit\sdk\"
    $env:VSLANG = '1033'
    $env:CL = $env:_CL_ = $env:_LINK_ = ''
    $env:LINK = '/debugtype:cv,fixup /ltcgout:Release\Illusion.obj'
    $cmd = '/nologo /useenv /rebuild /nocolor "' + $project + '\Illusion.sln" "Release|Win32"'
    Set-Content "$dest\windows.txt" ("Windows " + [Environment]::OSVersion.Version + " ACP=" + [Text.Encoding]::Default.CodePage) -Encoding ASCII
    $code = [Capture]::Build("$vc\vcbuild.exe", $cmd, $stage, "$project\Release\Illusion.exe",
        "$dest\link\Illusion.exe", "$dest\VCBuild.log")
    Get-Content "$dest\VCBuild.log" -Tail 3 | Write-Host
    if ($code -ne 0 -or !(Test-Path "$dest\link\Illusion.exe")) { throw "VCBuild / LINK capture failed $code" }
    Copy-Item "$project\Release" "$dest\native" -Recurse
    Copy-Item "$project\Illusion\Release" "$dest\intermediate" -Recurse
    Copy-Item 'E:\order.txt' $dest
    Save-ProjectList 'export'
    if ([Capture]::Digest("$dest\source.sha256") -ne [Capture]::Digest("$dest\export.sha256")) {
        throw 'Project files changed'
    }
    Test-InputManifest
    [IO.Compression.ZipFile]::CreateFromDirectory($dest, $output, [IO.Compression.CompressionLevel]::Fastest, $false)
    Write-Host ("Finished " + [Capture]::Digest("$dest\native\Illusion.exe"))
} finally {
    if ($mapped) { & subst.exe E: /D }
}
