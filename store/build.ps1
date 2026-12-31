$ErrorActionPreference = 'Stop'
Set-Location (Join-Path $PSScriptRoot '..')
$stage = Join-Path ([IO.Path]::GetTempPath()) ([guid]::NewGuid().ToString())
New-Item -Type Directory "$stage/Assets" | Out-Null
[xml]$manifest=Get-Content -Raw store/AppxManifest.xml
$pkg=$manifest.Package
$inputs=@($env:STORE_NAME,$env:STORE_PUBLISHER,$env:STORE_DISPLAY,$env:STORE_TITLE) | Where-Object { $_ }
$label='TEST-ONLY'
if ($inputs.Count -gt 0) {
  if ($inputs.Count -ne 4) { throw 'All four Store identity values must be set together' }
  $pkg.Identity.SetAttribute('Name',$env:STORE_NAME)
  $pkg.Identity.SetAttribute('Publisher',$env:STORE_PUBLISHER)
  $pkg.Properties.PublisherDisplayName=$env:STORE_DISPLAY
  $pkg.Properties.DisplayName=$env:STORE_TITLE
  $pkg.Applications.Application.VisualElements.SetAttribute('DisplayName',$env:STORE_TITLE)
  $label='Submission'
}
$pkg.Identity.SetAttribute('Version',"1.0.$env:GITHUB_RUN_NUMBER.0")
$manifest.Save("$stage/AppxManifest.xml")
Add-Type -AssemblyName System.Drawing
foreach ($entry in @{Store=50;Tile=150;Small=44}.GetEnumerator()) {
  $n=$entry.Value
  $icon=[Drawing.Icon]::new((Resolve-Path 'sky.ico').Path,128,128)
  $im=$icon.ToBitmap()
  $out=[Drawing.Bitmap]::new($im,$n,$n)
  $out.Save("$stage/Assets/$($entry.Key).png",[Drawing.Imaging.ImageFormat]::Png)
  $out.Dispose()
  $im.Dispose()
  $icon.Dispose()
}
& "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /lib:"${env:ProgramFiles(x86)}\Reference Assemblies\Microsoft\Framework\.NETFramework\v4.8" /codepage:65001 /target:winexe /platform:x64 /win32icon:sky.ico /define:STORE "/out:$stage\Skylook.exe" /r:System.Drawing.dll /r:System.Windows.Forms.dll /r:System.Security.dll /r:System.Web.Extensions.dll /r:Microsoft.CSharp.dll /r:System.Net.Http.dll intelligence\Skylook.cs
if ($LASTEXITCODE) {throw 'Compilation failed'}
$test=Start-Process "$stage/Skylook.exe" -ArgumentList '--test' -PassThru
if (!$test.WaitForExit(30000) -or $test.ExitCode -ne 0) {throw 'Offline test failed'}
$packer=Get-ChildItem "${env:ProgramFiles(x86)}\Windows Kits\10\bin\*\x64\makeappx.exe" | Sort-Object FullName -Descending | Select-Object -First 1
if (!$packer) {throw 'Windows SDK required'}
New-Item -Type Directory -Force output | Out-Null
$path=Join-Path $PWD "output/Skylook-$label-x64.msix"
& $packer.FullName pack /d $stage /p $path /o
if ($LASTEXITCODE) {throw 'MakeAppx validation failed'}
& $packer.FullName unpack /p $path /d "$stage-check" /o
if ($LASTEXITCODE) {throw 'Unpack failed'}
if ((Get-FileHash "$stage/Skylook.exe").Hash -ne (Get-FileHash "$stage-check/Skylook.exe").Hash) {throw 'Payload mismatch'}
(Get-FileHash $path).Hash | Tee-Object output/SHA256.txt
