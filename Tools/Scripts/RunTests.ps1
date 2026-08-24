# Copyright (c) 2025 Daft Software.

. $PSScriptRoot/SetupEnv.ps1

$buildTarget = "{0}Editor" -f $projectName

# Compile C++ for Development.
& $ubt -project="$uprojectPath" $buildTarget Win64 Development `
	-WaitMutex `
	-FromMsBuild `
	-architecture=x64 `

& $unrealCmd $uprojectPath -unattended -nopause -nullrhi -log -ExecCmds="Automation RunTests $projectName; Quit"
