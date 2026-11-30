$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'Resolve-VRBuild.ps1')
. (Join-Path $PSScriptRoot 'Startup-Helpers.ps1')
$launcherLog=Join-Path $PSScriptRoot 'TeardownVR-Launcher.log'
$transcribing=$false
$result=1
try {
 Start-Transcript -LiteralPath $launcherLog -Force | Out-Null
 $transcribing=$true
 Write-Host 'Teardown VR 2.0.1 - SteamVR/OpenVR startup'
 Write-Host 'Use a PC connection that exposes the headset to SteamVR. Direct OpenXR-only operation is not included.'
 Write-Host 'Connect Steam Link, Quest Link/Air Link, Virtual Desktop, or your SteamVR headset as usual. Existing SteamVR sessions stay open.'
 Write-Host "Launcher log: $launcherLog"
 $games=@(Get-Process teardown -ErrorAction SilentlyContinue)
 if($games.Count -eq 0){
  Write-Host 'Starting Teardown without closing SteamVR. Choose a map in the game.'
  Start-Process 'steam://rungameid/1167630' -WindowStyle Hidden
  $deadline=(Get-Date).AddMinutes(3)
  do {Start-Sleep -Milliseconds 500;$games=@(Get-Process teardown -ErrorAction SilentlyContinue)} while($games.Count -eq 0 -and (Get-Date) -lt $deadline)
 }
 if($games.Count -ne 1){throw 'Open exactly one Teardown instance through Steam, then run Enable-VR.cmd again.'}
 $game=$games[0]
 $processStart=$game.StartTime.ToUniversalTime()
 $profile=Resolve-VRBuild -ImageSize $game.MainModule.ModuleMemorySize
 Write-Host "Candidate runtime: $($profile.Name). Native code checks must still pass."
 Write-Host "Game PID: $($game.Id)"
 Write-Host "Bridge log: $($profile.Log)"
 Write-Host "Attachment log: $(Join-Path $profile.Bin 'SledgePortAttach.log')"
 & $profile.Attach $game.Id
 if($LASTEXITCODE -ne 0){throw "The initial game-code check or bridge load failed (code $LASTEXITCODE). See the attachment log above."}
 Write-Host 'Waiting for a loaded OpenGL level. Use the Steam launch option -gfxapi OpenGL.'
 $sceneReady=$false
 $deadline=(Get-Date).AddMinutes(15)
 do {
  $game.Refresh()
  if($game.HasExited){throw 'Teardown closed before VR could start.'}
  $snapshot=Get-VRSessionLog -Path $profile.Log -ProcessId $game.Id -ProcessStartUtc $processStart
  if($null -ne $snapshot -and $snapshot.SceneReady){$sceneReady=$true;break}
  Start-Sleep -Milliseconds 500
 } while((Get-Date) -lt $deadline)
 if(-not $sceneReady){throw 'No current-session OpenGL scene was detected. Keep a map loaded, check -gfxapi OpenGL, and send the launcher, attachment, and bridge logs if it persists.'}
 if(-not(Get-Process vrserver -ErrorAction SilentlyContinue)){
  Write-Host 'Starting SteamVR. Keep your headset connected through your chosen PC connection.'
  $startup=Find-SteamVRStartup
  if($startup){Start-Process -FilePath $startup -WindowStyle Hidden}
  else {Start-Process 'steam://rungameid/250820' -WindowStyle Hidden}
 }
 # A running server does not imply that its compositor is ready yet.
 $deadline=(Get-Date).AddSeconds(90)
 while(-not(Get-Process vrcompositor -ErrorAction SilentlyContinue)){
  $game.Refresh()
  if($game.HasExited){throw 'Teardown closed while waiting for SteamVR.'}
  if((Get-Date) -gt $deadline){throw 'SteamVR did not become ready. Connect the headset to this PC and confirm SteamVR can see it, then retry.'}
  Start-Sleep -Milliseconds 500
 }
 & $profile.Attach $game.Id --stereo
 if($LASTEXITCODE -ne 0){throw "The stereo-enable request failed (code $LASTEXITCODE). The bridge may already be loaded; see SledgePortAttach.log for the exact check."}
 Write-Host 'Stereo requested. Waiting for the headset to initialize...'
 $vrReady=$false
 $deadline=(Get-Date).AddSeconds(60)
 do {
  $game.Refresh()
  if($game.HasExited){throw 'Teardown closed while waiting for the headset.'}
  $snapshot=Get-VRSessionLog -Path $profile.Log -ProcessId $game.Id -ProcessStartUtc $processStart
  if($null -ne $snapshot -and $snapshot.VRReady){$vrReady=$true;break}
  Start-Sleep -Milliseconds 500
 } while((Get-Date) -lt $deadline)
 if(-not $vrReady){throw 'Stereo was requested, but headset initialization was not confirmed. Keep a map loaded and check that SteamVR sees your headset. The bridge will keep retrying; see SledgePort21.log.'}
 Write-Host 'SteamVR initialized. Select the Teardown window for controller input.'
 try {$focus=New-Object -ComObject WScript.Shell;[void]$focus.AppActivate($game.Id)} catch {Write-Host 'Select the Teardown window manually.'}
 $result=0
} catch {
 Write-Host "VR startup stopped: $($_.Exception.Message)"
 Write-Host "Diagnostic log: $launcherLog"
} finally {
 if($transcribing){Stop-Transcript | Out-Null}
}
exit $result
