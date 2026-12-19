# lancer.ps1 - VR-18 : compile et lance le panneau d'outils (simulateur NKXR, kit R3D 1.1.0),
# jalon 3 : tableau des consignes au-dessus du panneau et sons places.
#
# Lancement, depuis le dossier src, dans PowerShell :
#     powershell -ExecutionPolicy Bypass -File .\lancer.ps1
# Le kit R3D 1.1.0 doit etre dans src\Kits\R3D (voir README.md).
#
# Dans la fenetre : souris = tete, ZQSD = pas, clic droit tenu = saisir,
# fleche haut tenue puis relachee = teleportation, gauche/droite = 30 degres,
# I = inventaire, N = nouvelle journee, Page precedente / Page suivante
# (ou + / - du pave numerique) = IPD +/- 1 mm, R = IPD 63 mm, P = plafond,
# F = retourner l'image (haut / bas), Echap = quitter. Les consignes sont sur
# le tableau au-dessus du panneau (et en double dans le titre de la fenetre).
# Le detail est dans README.md.
#
# Temoin a un seul oeil, dessine directement dans la fenetre (chapitre 7) :
#     powershell -ExecutionPolicy Bypass -File .\lancer.ps1 -Mono
# En mode deux yeux, le programme enregistre aussi l'image qu'il pose dans la
# fenetre (fenetre.png) et le script l'ouvre a la fin.

param(
    # Un seul oeil, plein cadre : le chemin d'affichage du chapitre 7.
    [switch]$Mono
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
if ($null -eq $exe) {
    Write-Host "PanneauOutils.exe introuvable dans Build" -ForegroundColor Red
    exit 1
}
Write-Host "Executable : $($exe.FullName)" -ForegroundColor Green

foreach ($f in @("fenetre.png", "mesures_sortie.txt")) { if (Test-Path $f) { Remove-Item $f } }
if ($Mono) { $env:VR18_MONO = "1" } else { Remove-Item Env:VR18_MONO -ErrorAction SilentlyContinue }

$p = Start-Process -FilePath $exe.FullName -WorkingDirectory $PSScriptRoot -Wait -PassThru
Remove-Item Env:VR18_MONO -ErrorAction SilentlyContinue
Write-Host "Code de sortie : $($p.ExitCode) (0 = tout OK, 6 = cotes fausses, 7 = un outil non charge, 8 = tableau non cree)"
if (Test-Path "mesures_sortie.txt") {
    Get-Content "mesures_sortie.txt"
} elseif (Test-Path "logs\app.log") {
    Get-Content "logs\app.log" -Tail 30
}
if (Test-Path "fenetre.png") {
    Write-Host "L'image posee dans la fenetre : fenetre.png (ouverte)." -ForegroundColor Green
    Invoke-Item "fenetre.png"
}
