param(
    [switch]$UpdateExisting
)

$ErrorActionPreference = 'Stop'

$expectedHashes = @{
    'PatchLab.vst3' = '80401FA065E7F5400423DA01978FC532C0CA32FF46090FD3EB26E1F125132E02'
    'Field3D.vst3'  = 'B15FB2F15D7421E76BB140E46F97E527E546D9DDBEEB90CDEB760506350092B8'
}

$knownPreviousHashes = @{
    'PatchLab.vst3' = @(
        '62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B',
        'DF6B5C2C1B2D9D311605700150C615E6FC91675CEE7F2180A81B74F636B19FC5',
        '1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC'
    )
    'Field3D.vst3' = @(
        '8714308FAD884A97964607C52451E743CC5F21A445C368F329E0007483BE0615',
        'CC83DEBF1A8FC61DA257BFD13A582377F9BD6BE457E8526FD6CFB2DEE4DAE382',
        '1D108619ACC3E5EC7DF81D5E91EB5FA76C4DE1BA74D8FE141EA3470A759614F9',
        '81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8',
        '707B1DCD647AEE33DF1CD1EDF307C1449C2F57E1A4E2F213F39D90FC7F5349DC',
        '14DE58EFD25D709260D7606AD423A21E84361D4EABD574F2CB8C82D9DD24BF87',
        '2018771275DB68B6BCCDFF05DAFADA0B95672F9344C8E43A94B52921904C73DC',
        '7A62018A710E246F809413F09EA9D5CABDEDED915D7848D1FEF34009A6F1F064',
        '03C786F3F029301517CC2BA87149863C011F12C8600FEA6C1571C9891300F34A',
        'EB2126FA97167D52F69D2C6D5E1BAD573689751DF4CF6E92CEEA174FC9EBE25E'
    )
}

$sourceBundles = @{
    'PatchLab.vst3' = Join-Path $PSScriptRoot 'engine\Builds-VSTSynthReplix\PatchLab_artefacts\Release\VST3\PatchLab.vst3'
    'Field3D.vst3'  = Join-Path $PSScriptRoot 'field3d\Builds-VSTSynthReplix\Field3D_artefacts\Release\VST3\Field3D.vst3'
}
$destinationRoot = Join-Path $env:ProgramFiles 'Common Files\VST3'
$resourceDestinationRoot = Join-Path $env:ProgramData 'AudioTools\PatchLab'
$resourceSets = @(
    [pscustomobject]@{
        SourceRoot = Join-Path $PSScriptRoot 'engine\plugin\Resources\WavetablesFLAC'
        DestinationSubdirectory = 'Wavetables'
        Pattern = '*.wt2048'
        Required = $true
        ExpectedCount = 215
        Flat = $false
    },
    [pscustomobject]@{
        SourceRoot = Join-Path $PSScriptRoot 'engine\plugin\Resources\Presets'
        DestinationSubdirectory = 'Presets'
        Pattern = '*.xml'
        Required = $true
        ExpectedCount = 217
        Flat = $true
    }
)
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)

if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Run this script from an elevated PowerShell window. It installs the two hash-pinned VST3 bundles and PatchLab factory resources.'
}

if (-not (Test-Path -LiteralPath $destinationRoot -PathType Container)) {
    throw "Default VST3 folder not found: $destinationRoot"
}

$resourcePlans = [System.Collections.Generic.List[object]]::new()
foreach ($resourceSet in $resourceSets) {
    if (-not (Test-Path -LiteralPath $resourceSet.SourceRoot -PathType Container)) {
        throw "Required PatchLab resource folder is missing: $($resourceSet.SourceRoot)"
    }

    $resourceFiles = @(Get-ChildItem -LiteralPath $resourceSet.SourceRoot -Filter $resourceSet.Pattern -File -Recurse)
    if ($resourceSet.Required -and $resourceFiles.Count -eq 0) {
        throw "Required PatchLab resources are missing: $($resourceSet.SourceRoot)"
    }
    if ($resourceSet.ExpectedCount -gt 0 -and $resourceFiles.Count -ne $resourceSet.ExpectedCount) {
        throw "PatchLab resource inventory mismatch in $($resourceSet.SourceRoot). Expected $($resourceSet.ExpectedCount) files; found $($resourceFiles.Count)."
    }

    $normalizedSourceRoot = $resourceSet.SourceRoot.TrimEnd([char[]]@('\', '/'))
    foreach ($resourceFile in $resourceFiles) {
        if ($resourceSet.Flat) {
            $relativePath = $resourceFile.Name
        }
        else {
            $relativePath = $resourceFile.FullName.Substring($normalizedSourceRoot.Length).TrimStart([char[]]@('\', '/'))
        }
        $destinationRelativePath = Join-Path $resourceSet.DestinationSubdirectory $relativePath
        $resourceDestination = Join-Path $resourceDestinationRoot $destinationRelativePath
        $expectedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $resourceFile.FullName).Hash
        $needsInstall = $true

        if (Test-Path -LiteralPath $resourceDestination -PathType Leaf) {
            $existingHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $resourceDestination).Hash
            if ($existingHash -eq $expectedHash) {
                $needsInstall = $false
            }
            elseif (-not $UpdateExisting) {
                throw "Existing PatchLab resource differs; refusing to overwrite without -UpdateExisting: $resourceDestination"
            }
        }
        elseif (Test-Path -LiteralPath $resourceDestination) {
            throw "A non-file already occupies the PatchLab resource destination: $resourceDestination"
        }

        $resourcePlans.Add([pscustomobject]@{
            Source = $resourceFile.FullName
            Destination = $resourceDestination
            DestinationRelativePath = $destinationRelativePath
            ExpectedHash = $expectedHash
            NeedsInstall = $needsInstall
        })
    }
}

$verifiedSources = [System.Collections.Generic.List[object]]::new()
$alreadyCurrent = [System.Collections.Generic.List[string]]::new()
foreach ($bundleName in $expectedHashes.Keys) {
    $bundlePath = $sourceBundles[$bundleName]
    $binaryName = [IO.Path]::GetFileNameWithoutExtension($bundleName) + '.vst3'
    $binaryPath = Join-Path $bundlePath (Join-Path 'Contents\x86_64-win' $binaryName)
    $moduleInfoPath = Join-Path $bundlePath 'Contents\Resources\moduleinfo.json'

    if (-not (Test-Path -LiteralPath $binaryPath -PathType Leaf)) {
        throw "VST3 binary is missing: $binaryPath"
    }
    if (-not (Test-Path -LiteralPath $moduleInfoPath -PathType Leaf)) {
        throw "VST3 module metadata is missing: $moduleInfoPath"
    }

    $sourceHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $binaryPath).Hash
    if ($sourceHash -ne $expectedHashes[$bundleName]) {
        throw "Source hash mismatch for $bundleName. Expected $($expectedHashes[$bundleName]); got $sourceHash"
    }

    $destinationPath = Join-Path $destinationRoot $bundleName
    if (Test-Path -LiteralPath $destinationPath) {
        $installedBinary = Join-Path $destinationPath (Join-Path 'Contents\x86_64-win' $binaryName)
        if (-not (Test-Path -LiteralPath $installedBinary -PathType Leaf)) {
            throw "Existing VST3 bundle has no expected binary: $installedBinary"
        }
        $installedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $installedBinary).Hash
        if ($installedHash -eq $expectedHashes[$bundleName]) {
            $alreadyCurrent.Add($bundleName)
            continue
        }
        if (-not $UpdateExisting) {
            throw "Refusing to overwrite an existing VST3 bundle without -UpdateExisting: $destinationPath"
        }
        if ($installedHash -notin $knownPreviousHashes[$bundleName]) {
            throw "Existing $bundleName has an unrecognized SHA-256 ($installedHash); refusing to replace it."
        }
    }

    $verifiedSources.Add([pscustomobject]@{
        Name = $bundleName
        Source = $bundlePath
        Destination = $destinationPath
        ExpectedHash = $expectedHashes[$bundleName]
    })
}

$stagingRoot = Join-Path $destinationRoot ('.VSTSynthReplix-staging-' + [guid]::NewGuid().ToString('N'))
$backupRoot = Join-Path $destinationRoot ('.VSTSynthReplix-backup-' + [guid]::NewGuid().ToString('N'))
$resourceStagingRoot = Join-Path $env:ProgramData ('.VSTSynthReplix-resources-staging-' + [guid]::NewGuid().ToString('N'))
$resourceBackupRoot = Join-Path $env:ProgramData ('.VSTSynthReplix-resources-backup-' + [guid]::NewGuid().ToString('N'))
$installedPaths = [System.Collections.Generic.List[string]]::new()
$backedUpPaths = [System.Collections.Generic.List[object]]::new()
$installedResources = [System.Collections.Generic.List[string]]::new()
$backedUpResources = [System.Collections.Generic.List[object]]::new()

try {
    New-Item -ItemType Directory -Path $stagingRoot | Out-Null

    foreach ($item in $verifiedSources) {
        Copy-Item -LiteralPath $item.Source -Destination $stagingRoot -Recurse
        $stagedBundle = Join-Path $stagingRoot $item.Name
        $binaryName = [IO.Path]::GetFileNameWithoutExtension($item.Name) + '.vst3'
        $stagedBinary = Join-Path $stagedBundle (Join-Path 'Contents\x86_64-win' $binaryName)
        $stagedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $stagedBinary).Hash
        if ($stagedHash -ne $item.ExpectedHash) {
            throw "Staged hash mismatch for $($item.Name). Expected $($item.ExpectedHash); got $stagedHash"
        }
    }

    $resourcesToInstall = @($resourcePlans | Where-Object { $_.NeedsInstall })
    if ($resourcesToInstall.Count -gt 0) {
        New-Item -ItemType Directory -Path $resourceStagingRoot | Out-Null
        foreach ($item in $resourcesToInstall) {
            $stagedResource = Join-Path $resourceStagingRoot $item.DestinationRelativePath
            $stagedDirectory = Split-Path -Parent $stagedResource
            New-Item -ItemType Directory -Path $stagedDirectory -Force | Out-Null
            Copy-Item -LiteralPath $item.Source -Destination $stagedResource
            $stagedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $stagedResource).Hash
            if ($stagedHash -ne $item.ExpectedHash) {
                throw "Staged resource hash mismatch: $($item.Source)"
            }
        }
    }

    foreach ($item in $verifiedSources) {
        if (Test-Path -LiteralPath $item.Destination) {
            New-Item -ItemType Directory -Path $backupRoot -Force | Out-Null
            $backupPath = Join-Path $backupRoot $item.Name
            Move-Item -LiteralPath $item.Destination -Destination $backupPath
            $backedUpPaths.Add([pscustomobject]@{ Original = $item.Destination; Backup = $backupPath })
        }
        Move-Item -LiteralPath (Join-Path $stagingRoot $item.Name) -Destination $item.Destination
        $installedPaths.Add($item.Destination)
    }

    foreach ($item in $verifiedSources) {
        $binaryName = [IO.Path]::GetFileNameWithoutExtension($item.Name) + '.vst3'
        $installedBinary = Join-Path $item.Destination (Join-Path 'Contents\x86_64-win' $binaryName)
        $installedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $installedBinary).Hash
        if ($installedHash -ne $item.ExpectedHash) {
            throw "Installed hash mismatch for $($item.Name). Expected $($item.ExpectedHash); got $installedHash"
        }
        Write-Output "$($item.Name) installed; SHA-256 $installedHash"
    }

    foreach ($item in $resourcePlans) {
        if (-not $item.NeedsInstall) {
            continue
        }

        if (Test-Path -LiteralPath $item.Destination -PathType Leaf) {
            $currentHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $item.Destination).Hash
            if ($currentHash -eq $item.ExpectedHash) {
                continue
            }
            if (-not $UpdateExisting) {
                throw "PatchLab resource changed during install; refusing to overwrite: $($item.Destination)"
            }

            $resourceBackupPath = Join-Path $resourceBackupRoot $item.DestinationRelativePath
            New-Item -ItemType Directory -Path (Split-Path -Parent $resourceBackupPath) -Force | Out-Null
            Move-Item -LiteralPath $item.Destination -Destination $resourceBackupPath
            $backedUpResources.Add([pscustomobject]@{
                Original = $item.Destination
                Backup = $resourceBackupPath
            })
        }
        elseif (Test-Path -LiteralPath $item.Destination) {
            throw "A non-file appeared at the PatchLab resource destination: $($item.Destination)"
        }

        New-Item -ItemType Directory -Path (Split-Path -Parent $item.Destination) -Force | Out-Null
        $stagedResource = Join-Path $resourceStagingRoot $item.DestinationRelativePath
        $installedResources.Add($item.Destination)
        Copy-Item -LiteralPath $stagedResource -Destination $item.Destination
        $installedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $item.Destination).Hash
        if ($installedHash -ne $item.ExpectedHash) {
            throw "Installed resource hash mismatch: $($item.Destination)"
        }
    }

    Write-Output "PatchLab resources installed or already current: $($resourcePlans.Count) files"
    foreach ($bundleName in $alreadyCurrent) {
        Write-Output "$bundleName already current; no changes made"
    }
    if ($backedUpPaths.Count -gt 0) {
        Write-Output "Previous bundles retained at $backupRoot for rollback"
    }
    if ($backedUpResources.Count -gt 0) {
        Write-Output "Previous resources retained at $resourceBackupRoot for rollback"
    }
}
catch {
    for ($index = $installedResources.Count - 1; $index -ge 0; $index--) {
        $installedResource = $installedResources[$index]
        if (Test-Path -LiteralPath $installedResource -PathType Leaf) {
            Remove-Item -LiteralPath $installedResource -Force
        }
    }
    for ($index = $backedUpResources.Count - 1; $index -ge 0; $index--) {
        $backup = $backedUpResources[$index]
        if ((Test-Path -LiteralPath $backup.Backup -PathType Leaf) -and -not (Test-Path -LiteralPath $backup.Original)) {
            New-Item -ItemType Directory -Path (Split-Path -Parent $backup.Original) -Force | Out-Null
            Move-Item -LiteralPath $backup.Backup -Destination $backup.Original
        }
    }
    foreach ($installedPath in $installedPaths) {
        if (Test-Path -LiteralPath $installedPath -PathType Container) {
            Remove-Item -LiteralPath $installedPath -Recurse -Force
        }
    }
    for ($index = $backedUpPaths.Count - 1; $index -ge 0; $index--) {
        $backup = $backedUpPaths[$index]
        $backupExists = Test-Path -LiteralPath $backup.Backup -PathType Container
        $originalMissing = -not (Test-Path -LiteralPath $backup.Original)
        if ($backupExists -and $originalMissing) {
            Move-Item -LiteralPath $backup.Backup -Destination $backup.Original
        }
    }
    throw
}
finally {
    if (Test-Path -LiteralPath $stagingRoot -PathType Container) {
        Remove-Item -LiteralPath $stagingRoot -Recurse -Force
    }
    if (Test-Path -LiteralPath $resourceStagingRoot -PathType Container) {
        Remove-Item -LiteralPath $resourceStagingRoot -Recurse -Force
    }
    if (Test-Path -LiteralPath $backupRoot -PathType Container) {
        $backupEntryCount = @(Get-ChildItem -LiteralPath $backupRoot -Force).Count
        if ($backupEntryCount -eq 0) {
            Remove-Item -LiteralPath $backupRoot -Force
        }
    }
    if (Test-Path -LiteralPath $resourceBackupRoot -PathType Container) {
        $backupEntryCount = @(Get-ChildItem -LiteralPath $resourceBackupRoot -Force).Count
        if ($backupEntryCount -eq 0) {
            Remove-Item -LiteralPath $resourceBackupRoot -Force
        }
    }
}
