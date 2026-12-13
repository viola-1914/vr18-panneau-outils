# lancer.ps1 - VR-18 : compile et lance le panneau d'outils (simulateur NKXR).
#
# Lancement, depuis le dossier src, dans PowerShell :
#     powershell -ExecutionPolicy Bypass -File .\lancer.ps1
# Si le code source de Nkentseu n'est pas au meme endroit que chez Ines :
#     powershell -ExecutionPolicy Bypass -File .\lancer.ps1 -NkentseuSource "D:\chemin\vers\Nkentseu"
#
# Dans la fenetre : souris = tete, ZQSD = pas, clic droit tenu = saisir,
# fleche haut tenue puis relachee = teleportation, gauche/droite = 30 degres,
# I = inventaire, N = nouvelle journee, Page precedente / Page suivante
# (ou + / - du pave numerique) = IPD +/- 1 mm, R = IPD 63 mm, P = plafond,
# F = retourner l'image (haut / bas), Echap = quitter. L'aide et les messages
# s'affichent dans le titre de la fenetre. Le detail est dans README.md.
#
# Temoin a un seul oeil, dessine directement dans la fenetre (chapitre 7) :
#     powershell -ExecutionPolicy Bypass -File .\lancer.ps1 -Mono
# En mode deux yeux, le programme enregistre aussi l'image qu'il pose dans la
# fenetre (fenetre.png) et le script l'ouvre a la fin.

param(
    # Code source de Nkentseu : il contient Resources\NKRenderer (shaders).
    [string]$NkentseuSource = "C:\Users\HP\Documents\GitHub\Nkentseu",
    # Un seul oeil, plein cadre : le chemin d'affichage du chapitre 7.
    [switch]$Mono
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
if ($null -eq $exe) {
    Write-Host "PanneauOutils.exe introuvable dans Build" -ForegroundColor Red
    exit 1
}
Write-Host "Executable : $($exe.FullName)" -ForegroundColor Green

foreach ($f in @("fenetre.png", "mesures_sortie.txt")) { if (Test-Path $f) { Remove-Item $f } }
if ($Mono) { $env:VR18_MONO = "1" } else { Remove-Item Env:VR18_MONO -ErrorAction SilentlyContinue }

$p = Start-Process -FilePath $exe.FullName -WorkingDirectory $PSScriptRoot -Wait -PassThru
Remove-Item Env:VR18_MONO -ErrorAction SilentlyContinue
Write-Host "Code de sortie : $($p.ExitCode) (0 = tout OK, 6 = cotes fausses, 7 = un outil non charge)"
if (Test-Path "mesures_sortie.txt") {
    Get-Content "mesures_sortie.txt" | Select-Object -First 7
} elseif (Test-Path "logs\app.log") {
    Get-Content "logs\app.log" -Tail 30
}
if (Test-Path "fenetre.png") {
    Write-Host "L'image posee dans la fenetre : fenetre.png (ouverte)." -ForegroundColor Green
    Invoke-Item "fenetre.png"
}
