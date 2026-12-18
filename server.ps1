# Cyber Chowki PF - launcher. Serves the GUI and types menu choices into cyber_chowki.exe (your C++ program).
$dir = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $dir
$exe = Join-Path $dir 'cyber_chowki.exe'
if (-not (Test-Path $exe)) {
  Write-Host 'cyber_chowki.exe was not found in this folder.' -ForegroundColor Red
  Write-Host 'Open cyber_chowki.cpp in Dev-C++ and press F9 (Compile), then run start.bat again.'
  Read-Host 'Press Enter to close'; exit
}
$port = 8080
$l = New-Object System.Net.HttpListener
$l.Prefixes.Add("http://localhost:$port/")
try { $l.Start() } catch { Write-Host "Could not start on port $port (is it already running?)" -ForegroundColor Red; Read-Host 'Press Enter'; exit }
Write-Host "Cyber Chowki PF is running at http://localhost:$port/  (close this window to stop)" -ForegroundColor Green
Start-Process "http://localhost:$port/"
while ($l.IsListening) {
  $c = $l.GetContext(); $req = $c.Request; $res = $c.Response
  $type = 'text/plain; charset=utf-8'; $text = ''; $code = 200
  try {
    $path = $req.Url.AbsolutePath
    $body = ''
    if ($req.HttpMethod -eq 'POST') { $sr = New-Object System.IO.StreamReader($req.InputStream, [Text.Encoding]::UTF8); $body = $sr.ReadToEnd() }
    if ($req.HttpMethod -eq 'POST' -and $path -eq '/api/run') {
      # only menu keystrokes are allowed: digits and new lines
      if ($body -notmatch '^[0-9\r\n]{1,4000}$') { $code = 400; $text = 'ERR bad input' }
      else {
        [IO.File]::WriteAllText((Join-Path $dir 'input.txt'), $body)
        Remove-Item (Join-Path $dir 'out.txt') -ErrorAction SilentlyContinue
        Start-Process -FilePath $exe -WorkingDirectory $dir -Wait -WindowStyle Hidden -RedirectStandardInput (Join-Path $dir 'input.txt') -RedirectStandardOutput (Join-Path $dir 'out.txt') | Out-Null
        if (Test-Path (Join-Path $dir 'out.txt')) { $text = [IO.File]::ReadAllText((Join-Path $dir 'out.txt')) }
      }
    } elseif ($req.HttpMethod -eq 'POST' -and $path -eq '/api/write') {
      # add / edit / delete a user: replace pcs.txt, only if every line has the pcs.txt format
      $ok = $true; $n = 0
      foreach ($ln in ($body -split "`n")) { $t = $ln.Trim(); if ($t -eq '') { continue }
        $w = $t -split '\s+'
        if ($w.Count -lt 4 -or $w[0] -notmatch '^\d+$' -or $w[3] -notmatch '^\d+$' -or $w.Count -ne (4 + [int]$w[3])) { $ok = $false }
        foreach ($x in $w[3..($w.Count-1)]) { if ($x -notmatch '^\d+$') { $ok = $false } }
        $n++ }
      if ($ok) { [IO.File]::WriteAllText((Join-Path $dir 'pcs.txt'), $body); $text = 'OK' } else { $code = 400; $text = 'ERR that is not the pcs.txt format' }
    } elseif ($path -eq '/api/file') {
      $f = Join-Path $dir 'pcs.txt'
      if (Test-Path $f) { $text = [IO.File]::ReadAllText($f) }
    } elseif ($path -eq '/' -or $path -eq '/index.html') {
      $type = 'text/html; charset=utf-8'
      $text = [IO.File]::ReadAllText((Join-Path $dir 'index.html'))
    } else { $code = 404; $text = 'not found' }
  } catch { $code = 500; $text = 'ERR ' + $_.Exception.Message }
  $bytes = [Text.Encoding]::UTF8.GetBytes($text)
  $res.StatusCode = $code; $res.ContentType = $type; $res.ContentLength64 = $bytes.Length
  $res.OutputStream.Write($bytes, 0, $bytes.Length); $res.OutputStream.Close()
}
