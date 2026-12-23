param([string]$Program = '.\huffman.exe')

# Run from the lab12 directory.
$ErrorActionPreference = 'Stop'
$work = Join-Path ([System.IO.Path]::GetTempPath()) ([System.Guid]::NewGuid().ToString())
New-Item -ItemType Directory -Path $work | Out-Null

try {
    $plays = 'texts\hamlet.txt', 'texts\macbeth.txt', 'texts\romeo-and-juliet.txt'
    $empty = Join-Path $work 'empty'
    $oneSymbol = Join-Path $work 'one-symbol'
    $mixed = Join-Path $work 'mixed-bytes'
    $allBytes = Join-Path $work 'all-bytes'
    $packed = Join-Path $work 'packed.huf'
    $restored = Join-Path $work 'restored'

    # Write the same four small inputs as the shell script.
    [System.IO.File]::WriteAllBytes($empty, [byte[]]@())
    [System.IO.File]::WriteAllBytes($oneSymbol, [byte[]](@(65) * 11))
    [System.IO.File]::WriteAllBytes($mixed, [byte[]](65, 0, 66, 255, 65, 13, 10))
    [System.IO.File]::WriteAllBytes($allBytes, [byte[]](0..255))

    $inputs = $plays + @($empty, $oneSymbol, $mixed, $allBytes)
    foreach ($inputFile in $inputs) {
        Write-Host "Testing $(Split-Path -Leaf $inputFile)"

        & $Program -c $inputFile $packed
        if ($LASTEXITCODE -ne 0) { throw "Compression failed for $inputFile" }

        & $Program -d $packed $restored
        if ($LASTEXITCODE -ne 0) { throw "Decompression failed for $inputFile" }

        fc.exe /b $inputFile $restored | Out-Null
        if ($LASTEXITCODE -ne 0) { throw "Byte comparison failed for $inputFile" }

        if ($inputFile -in $plays) {
            $original = (Get-Item -LiteralPath $inputFile).Length
            $compressed = (Get-Item -LiteralPath $packed).Length
            $ratio = 100 * $compressed / $original
            Write-Host ('  {0} -> {1} bytes ({2:F2}%)' -f $original, $compressed, $ratio)
            if ($ratio -gt 70) { throw "Compression ratio exceeds 70% for $inputFile" }
        }
    }

    Write-Host 'PASS: all 7 files restored byte for byte, and all 3 plays meet the 70% limit.'
}
finally {
    Remove-Item -LiteralPath $work -Recurse -Force
}
