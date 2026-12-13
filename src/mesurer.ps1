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
    [Parameter(Mandatory = $true)][string]$Prenom,
    [string]$NkentseuSource = "C:\Users\HP\Documents\GitHub\Nkentseu"
)

$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

$sourceResources = Join-Path $NkentseuSource "Resources"
if (-not (Test-Path (Join-Path $sourceResources "NKRenderer"))) {
    Write-Host "Introuvable : $sourceResources\NKRenderer" -ForegroundColor Red
    Write-Host "Relancez avec -NkentseuSource ""<dossier du code source de Nkentseu>""" -ForegroundColor Yellow
    exit 1
}
if (-not (Test-Path "Resources")) {
    cmd /c mklink /J Resources "$sourceResources" | Out-Null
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
