Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$launcher = Join-Path $root 'Launch.exe'
$exeName = @('SML_DX','SML2_DX') | Where-Object { Test-Path (Join-Path $root ($_ + '.exe')) } | Select-Object -First 1
if (-not $exeName) { $exeName = 'SML_DX' }
$title = if ($exeName -eq 'SML2_DX') { 'Super Mario Land 2 DX' } else { 'Super Mario Land DX' }
$form = New-Object Windows.Forms.Form
$form.Text = "$title — Settings"
$form.StartPosition = 'CenterScreen'
$form.Size = New-Object Drawing.Size(520,430)
$form.MinimumSize = $form.Size
$form.Font = New-Object Drawing.Font('Segoe UI',10)
$head = New-Object Windows.Forms.Label
$head.Text = "$title`nChoose your display and startup settings"
$head.Location = '24,18'; $head.Size = '450,56'; $head.Font = New-Object Drawing.Font('Segoe UI',14,[Drawing.FontStyle]::Bold); $form.Controls.Add($head)
$aspectLabel = New-Object Windows.Forms.Label; $aspectLabel.Text='Display'; $aspectLabel.Location='26,92'; $aspectLabel.Size='150,24'; $form.Controls.Add($aspectLabel)
$aspect = New-Object Windows.Forms.ComboBox; $aspect.DropDownStyle='DropDownList'; $aspect.Items.AddRange(@('Original handheld + frame','4:3 stretched','16:9 stretched')); $aspect.SelectedIndex=0; $aspect.Location='190,88'; $aspect.Size='270,30'; $form.Controls.Add($aspect)
$full = New-Object Windows.Forms.CheckBox; $full.Text='Start in fullscreen'; $full.Checked=$true; $full.Location='26,142'; $full.Size='240,28'; $form.Controls.Add($full)
$languageLabel=New-Object Windows.Forms.Label; $languageLabel.Text='Menu language'; $languageLabel.Location='26,190'; $languageLabel.Size='150,24'; $form.Controls.Add($languageLabel)
$lang=New-Object Windows.Forms.ComboBox; $lang.DropDownStyle='DropDownList'; $lang.Items.AddRange(@('English','Deutsch')); $lang.SelectedIndex=1; $lang.Location='190,186'; $lang.Size='270,30'; $form.Controls.Add($lang)
$note=New-Object Windows.Forms.Label; $note.Text='Cheats, rewind, fast-forward and controller mapping are available from the in-game Menu.'; $note.Location='26,238'; $note.Size='440,48'; $note.ForeColor=[Drawing.Color]::FromArgb(80,80,80); $form.Controls.Add($note)
$save=New-Object Windows.Forms.Button; $save.Text='Open save folder'; $save.Location='26,318'; $save.Size='145,38'; $form.Controls.Add($save)
$save.Add_Click({ Start-Process $launcher -ArgumentList '--open-data' })
$start=New-Object Windows.Forms.Button; $start.Text='Save and Play'; $start.Location='290,318'; $start.Size='170,38'; $start.DialogResult='OK'; $form.Controls.Add($start); $form.AcceptButton=$start
if ($form.ShowDialog() -ne [Windows.Forms.DialogResult]::OK) { exit }
$userDir=Join-Path $env:LOCALAPPDATA ("edremix\"+$exeName)
New-Item -ItemType Directory -Force -Path $userDir | Out-Null
$prefs=Join-Path $userDir 'runtime_prefs.ini'
if (Test-Path $prefs) { $lines=[IO.File]::ReadAllLines($prefs) } else { $lines=@() }
$lines=@($lines | Where-Object { $_ -notmatch '^video\.fullscreen=' }) + ('video.fullscreen=' + [int]$full.Checked)
[IO.File]::WriteAllLines($prefs,$lines,[Text.UTF8Encoding]::new($false))
[IO.File]::WriteAllText((Join-Path $userDir 'ui_language.ini'), ('language=' + $(if($lang.SelectedIndex -eq 1){'de'}else{'en'})), [Text.UTF8Encoding]::new($false))
$arg=@('--original','--4-3','--16-9')[$aspect.SelectedIndex]
Start-Process $launcher -ArgumentList $arg

