# mesurer.ps1 - VR-18, jalons 1 et 2 : le temps d'image, mesure sur VOTRE machine.
#
# Compile l'atelier, puis le lance deux fois, 1040 images chacune (il se ferme
# seul ; on garde 1000 intervalles apres 30 images de demarrage) :
#   1. telle quelle : la salle attend l'ecran (synchro verticale oui)
#   2. avec NK_VK_MAILBOX=1 : sans cette attente (synchro verticale non)
# Puis il ecrit dans ma_ligne_mesures.txt les deux lignes du tableau de
# MESURES.md, a recopier telles quelles (machine, interface, date, chiffres).
#
# Lancement, depuis le dossier src, dans PowerShell :
#     powershell -ExecutionPolicy Bypass -File .\mesurer.ps1 -Prenom Ines
# Pendant les mesures, ne touchez ni la souris ni le clavier.

param(
    [Parameter(Mandatory = $true)][string]$Prenom
)

$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

# Le kit R3D 1.1.0 doit etre dans src\Kits\R3D (il n'est pas dans le depot).
if (-not (Test-Path "Kits\R3D\R3D.jenga")) {
    Write-Host "Introuvable : src\Kits\R3D\R3D.jenga" -ForegroundColor Red
    Write-Host "Decompressez le kit R3D 1.1.0 et posez son dossier R3D dans src\Kits (voir README.md)." -ForegroundColor Yellow
    exit 1
}
# L'ancien raccourci src\Resources (vers le code source de Nkentseu) passerait
# avant les nuanceurs du kit : on le retire. rmdir sans /S n'enleve que le
# raccourci, jamais les fichiers vers lesquels il pointe.
if (Test-Path "Resources") {
    cmd /c rmdir Resources
    if (Test-Path "Resources") {
        Write-Host "Le dossier src\Resources existe encore : renommez-le ou supprimez-le, puis relancez." -ForegroundColor Red
        exit 1
    }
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

function Mesurer([bool]$sansAttente) {
    if (Test-Path "mesures_sortie.txt") { Remove-Item "mesures_sortie.txt" }
    $env:MASALLE_EXIT = "1040"
    if ($sansAttente) { $env:NK_VK_MAILBOX = "1" } else { Remove-Item Env:NK_VK_MAILBOX -ErrorAction SilentlyContinue }
    Write-Host "Mesure (sans attente = $sansAttente), environ 20 secondes, ne touchez a rien..." -ForegroundColor Green
    Start-Process -FilePath $exe.FullName -WorkingDirectory $PSScriptRoot -Wait
    Remove-Item Env:MASALLE_EXIT, Env:NK_VK_MAILBOX -ErrorAction SilentlyContinue
    if (-not (Test-Path "mesures_sortie.txt")) {
        Write-Host "  aucune sortie" -ForegroundColor Red
        exit 1
    }
    $valeurs = @{}
    foreach ($ligne in Get-Content "mesures_sortie.txt") {
        if ($ligne -match "^([a-z_0-9]+)=(.*)$") { $valeurs[$Matches[1]] = $Matches[2] }
    }
    return $valeurs
}

$cpu = (Get-CimInstance Win32_Processor | Select-Object -First 1).Name.Trim()
$gpu = Get-CimInstance Win32_VideoController | Select-Object -First 1
$machine = "$cpu ; $($gpu.Name) ; ecran $($gpu.CurrentHorizontalResolution)x$($gpu.CurrentVerticalResolution) a $($gpu.CurrentRefreshRate) Hz"
$date = Get-Date -Format "yyyy-MM-dd"

$lignes = @()
foreach ($sansAttente in @($false, $true)) {
    $v = Mesurer $sansAttente
    $synchro = if ($sansAttente) { "non" } else { "oui" }
    $methode = "$($v['intervalles']) intervalles apres 30 images, deux yeux 640x720 (simulateur NKXR), outils charges $($v['outils_charges'])/5, synchro verticale $synchro"
    $hors = "$($v['hors_budget_90hz']) / $($v['intervalles']) au-dessus de 11,1 ms (90 Hz) ; $($v['hors_budget_72hz']) au-dessus de 13,9 ms (72 Hz)"
    $lignes += "| $Prenom | $machine | $($v['api']) | $methode | $date | $($v['mediane_ms']) | $($v['max_ms']) | $hors |"
}
$lignes | Set-Content "ma_ligne_mesures.txt" -Encoding UTF8

Write-Host "`nA recopier dans MESURES.md (fichier ma_ligne_mesures.txt) :" -ForegroundColor Green
$lignes
