# mesurer_s4.ps1 - VR-18, jalon 4 : le cout de la stereo et l'optimisation de
# la copie, mesures sur VOTRE machine, dans les memes conditions.
#
# Compile l'atelier, puis le lance six fois, 1040 images chacune (il se ferme
# seul ; on garde 1000 intervalles apres 30 images de demarrage), toujours
# SANS attente de l'ecran (synchro verticale non : sinon toutes les mesures
# collent a 16,7 ms sur un ecran a 60 Hz et on ne voit aucune difference) :
#   A. deux yeux, copie d'apres (paire brute, 722 copies par image)
#   B. un seul oeil dessine (VR18_YEUX=1), copie d'apres : A - B = cout du deuxieme oeil
#   C. deux yeux, copie d'avant (VR18_COPIE=lignes, 1440 copies par image) : C - A = gain
# dans l'ordre A, B, C, A, B, C (deux essais de chaque, alternes).
# Il ecrit dans ma_ligne_mesures_s4.txt les lignes du tableau de MESURES.md
# (semaine 4), a recopier telles quelles, et les deux differences.
#
# Lancement, depuis le dossier src, dans le terminal de NKCode :
#     powershell -ExecutionPolicy Bypass -File .\mesurer_s4.ps1 -Prenom Ines
# Avant : brancher le chargeur, fermer les autres programmes.
# Pendant les mesures (environ 2 minutes), ne touchez ni la souris ni le clavier.

param(
    [Parameter(Mandatory = $true)][string]$Prenom
)

$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

if (-not (Test-Path "Kits\R3D\R3D.jenga")) {
    Write-Host "Introuvable : src\Kits\R3D\R3D.jenga" -ForegroundColor Red
    Write-Host "Decompressez le kit R3D 1.1.0 et posez son dossier R3D dans src\Kits (voir README.md)." -ForegroundColor Yellow
    exit 1
}
if (Test-Path "Resources") {
    cmd /c rmdir Resources
}

Write-Host "Compilation..."
jenga build --config Release
if ($LASTEXITCODE -ne 0) {
    Write-Host "La compilation a echoue." -ForegroundColor Red
    exit 1
}
$exe = Get-ChildItem -Path "Build" -Recurse -Filter "PanneauOutils.exe" |
    Where-Object { $_.FullName -match "Release" } |
    Select-Object -First 1
if ($null -eq $exe) {
    Write-Host "PanneauOutils.exe introuvable dans Build" -ForegroundColor Red
    exit 1
}

$configs = @{
    "A" = @{ Nom = "deux yeux, copie apres (722 copies)"; Yeux = ""; Copie = "" }
    "B" = @{ Nom = "un oeil dessine, copie apres (722 copies)"; Yeux = "1"; Copie = "" }
    "C" = @{ Nom = "deux yeux, copie avant (1440 copies)"; Yeux = ""; Copie = "lignes" }
}

function Lancer($cfg) {
    if (Test-Path "mesures_sortie.txt") { Remove-Item "mesures_sortie.txt" }
    $env:MASALLE_EXIT = "1040"
    $env:NK_VK_MAILBOX = "1"
    if ($cfg.Yeux -ne "") { $env:VR18_YEUX = $cfg.Yeux } else { Remove-Item Env:VR18_YEUX -ErrorAction SilentlyContinue }
    if ($cfg.Copie -ne "") { $env:VR18_COPIE = $cfg.Copie } else { Remove-Item Env:VR18_COPIE -ErrorAction SilentlyContinue }
    Remove-Item Env:VR18_MONO -ErrorAction SilentlyContinue
    $p = Start-Process -FilePath $exe.FullName -WorkingDirectory $PSScriptRoot -Wait -PassThru
    Remove-Item Env:MASALLE_EXIT, Env:NK_VK_MAILBOX, Env:VR18_YEUX, Env:VR18_COPIE -ErrorAction SilentlyContinue
    if (-not (Test-Path "mesures_sortie.txt")) {
        Write-Host "  aucune sortie (code $($p.ExitCode))" -ForegroundColor Red
        exit 1
    }
    $v = @{ code = $p.ExitCode }
    foreach ($ligne in Get-Content "mesures_sortie.txt") {
        if ($ligne -match "^([a-z_0-9]+)=(.*)$") { $v[$Matches[1]] = $Matches[2] }
    }
    return $v
}

function Nombre($texte) {
    return [double]::Parse($texte, [System.Globalization.CultureInfo]::InvariantCulture)
}
function Texte($x) {
    return $x.ToString("0.000", [System.Globalization.CultureInfo]::InvariantCulture)
}

$cpu = (Get-CimInstance Win32_Processor | Select-Object -First 1).Name.Trim()
$gpu = Get-CimInstance Win32_VideoController | Select-Object -First 1
$machine = "$cpu ; $($gpu.Name) ; ecran $($gpu.CurrentHorizontalResolution)x$($gpu.CurrentVerticalResolution) a $($gpu.CurrentRefreshRate) Hz"
$date = Get-Date -Format "yyyy-MM-dd"

$resultats = @{ "A" = @(); "B" = @(); "C" = @() }
$lignes = @()
$essai = 0
foreach ($tour in 1..2) {
    foreach ($cle in @("A", "B", "C")) {
        $essai++
        $cfg = $configs[$cle]
        Write-Host "Essai $essai sur 6 : $cle, $($cfg.Nom), environ 20 secondes, ne touchez a rien..." -ForegroundColor Green
        $v = Lancer $cfg
        $resultats[$cle] += $v
        $lignes += "| $Prenom | $machine | $($v['api']) | $cle : $($cfg.Nom) ; yeux_dessines=$($v['yeux_dessines']) ; copies_par_image=$($v['copies_par_image']) ; essai $tour | $date | $($v['mediane_ms']) | $($v['max_ms']) | $($v['rendu_mediane_ms']) | $($v['intervalles']) | $($v['code']) |"
    }
}

function Moyenne($liste, $champ) {
    $s = 0.0
    foreach ($v in $liste) { $s += Nombre $v[$champ] }
    return $s / $liste.Count
}
$a = Moyenne $resultats["A"] "mediane_ms"
$b = Moyenne $resultats["B"] "mediane_ms"
$c = Moyenne $resultats["C"] "mediane_ms"
$ra = Moyenne $resultats["A"] "rendu_mediane_ms"
$rb = Moyenne $resultats["B"] "rendu_mediane_ms"
$rc = Moyenne $resultats["C"] "rendu_mediane_ms"

$lignes += ""
$lignes += "Moyenne des deux essais (mediane du temps d'image ; mediane du temps de rendu) :"
$lignes += "- A, deux yeux, copie apres : $(Texte $a) ms ; $(Texte $ra) ms"
$lignes += "- B, un oeil, copie apres : $(Texte $b) ms ; $(Texte $rb) ms"
$lignes += "- C, deux yeux, copie avant : $(Texte $c) ms ; $(Texte $rc) ms"
$lignes += "Cout du deuxieme oeil (A - B) : $(Texte ($a - $b)) ms par image ; temps de rendu : $(Texte ($ra - $rb)) ms"
$lignes += "Gain de la copie (C - A) : $(Texte ($c - $a)) ms par image ; temps de rendu : $(Texte ($rc - $ra)) ms"
$lignes | Set-Content "ma_ligne_mesures_s4.txt" -Encoding UTF8

Write-Host "`nA recopier dans MESURES.md (fichier src\ma_ligne_mesures_s4.txt) :" -ForegroundColor Green
$lignes
