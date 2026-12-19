param([ValidateSet("cl","clang-cl","clang","bcc64x","bcc32x","vs")]
      [string]$Compiler = "cl")
$ErrorActionPreference = 'Stop'
switch ($Compiler) {
    "cl" { & "$PSScriptRoot\build_vs.bat" }
    "vs" { & "$PSScriptRoot\cr8_vs_prj.bat" }
    default { & "$PSScriptRoot\build_borland.bat" $Compiler }
}
exit $LASTEXITCODE
