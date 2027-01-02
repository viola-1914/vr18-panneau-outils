# tester_piece.ps1 - VR-18, jalon 5 : la piece se garde et se recharge.
#
# Compile l'atelier, puis le lance sept fois, quelques secondes chacune (il se
# ferme seul apres 60 images), chaque fois avec un fichier de piece prepare
# dans un dossier d'essai (VR18_PIECE), jamais avec votre vraie piece :
#   1. absent    : aucun fichier          -> la piece par defaut
#   2. valide    : 5 outils, 2 ranges     -> 5 repris, 2 ranges au depart
#   3. version   : version 2              -> refuse, piece par defaut
#   4. casse     : 1 ligne juste, 5 fausses -> 1 repris, 5 ignorees, dites
#   5. corrige   : orientation de longueur 2 -> reprise, et corrigee
#   6. secours   : seul piece.txt.tmp     -> repris depuis le .tmp
#   7. banc      : 200 ecritures de la piece -> duree d'une ecriture
# Il ecrit dans ma_ligne_tests_s5.txt une ligne par essai (attendu, obtenu,
# OK ou ECART), a recopier dans MESURES.md.
#
# Lancement, depuis le dossier src, dans le terminal de NKCode :
#     powershell -ExecutionPolicy Bypass -File .\tester_piece.ps1 -Prenom Ines
# Pendant les essais (environ une minute), ne touchez ni la souris ni le clavier.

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
jenga build --config Release | Out-Host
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

$dossier = Join-Path $env:TEMP "vr18-essais-piece"
if (Test-Path $dossier) { Remove-Item $dossier -Recurse -Force }
New-Item -ItemType Directory -Force $dossier | Out-Null

$entete = "vr18-piece 1"
$valide = @(
    $entete,
    "# outil identifiant etat px py pz qx qy qz qw",
    "outil station_air_chaud LIBRE 0.14 0.87 0.2 0 0 0 1",
    "outil fer_a_souder RANGE 0.2 1.22 0.025 0.707106769 0 0 0.707106769",
    "outil multimetre RANGE 0.43 1.5 0.034 0.707106769 0 0 0.707106769",
    "outil colle_t7000 LIBRE 1.3 0.0125 0.6 0 0 0 1",
    "outil metre_ruban LIBRE 0.62 0.84 0.1 0 0 0 1"
)
$essais = @(
    @{ Nom = "absent"; Fichier = $null; Tmp = $null; Banc = $false;
       Attendu = "aucun fichier, piece par defaut"; Ranges = "0" },
    @{ Nom = "valide"; Fichier = $valide; Tmp = $null; Banc = $false;
       Attendu = "lu, 5 repris, 0 ignore(s), 0 corrige(s)"; Ranges = "2" },
    @{ Nom = "version"; Fichier = @("vr18-piece 2", "outil multimetre RANGE 0.43 1.5 0.034 0.707106769 0 0 0.707106769"); Tmp = $null; Banc = $false;
       Attendu = "refuse (version), piece par defaut"; Ranges = "0" },
    @{ Nom = "casse"; Banc = $false; Tmp = $null; Fichier = @(
           $entete,
           "outil multimetre RANGE 0.43 1.5 0.034 0.707106769 0 0 0.707106769",
           "outil fer_a_souder RANGE 0.2 1.22",
           "outil marteau LIBRE 1 0.02 0.6 0 0 0 1",
           "outil multimetre LIBRE 1 0.02 0.6 0 0 0 1",
           "outil colle_t7000 LIBRE 1 0.0125 0.6 0 0 0 0",
           "outil metre_ruban LIBRE 5 0.02 0.6 0 0 0 1");
       Attendu = "lu, 1 repris, 5 ignore(s) [3 TRONQUEE, 4 INCONNU, 5 DOUBLON, 6 ORIENTATION, 7 HORS_PIECE], 0 corrige(s)"; Ranges = "1" },
    @{ Nom = "corrige"; Fichier = @($entete, "outil colle_t7000 LIBRE 1.2 0.0125 0.6 0 0 0 2"); Tmp = $null; Banc = $false;
       Attendu = "lu, 1 repris, 0 ignore(s), 1 corrige(s)"; Ranges = "0" },
    @{ Nom = "secours"; Fichier = $null; Tmp = $valide; Banc = $false;
       Attendu = "lu (depuis le .tmp), 5 repris, 0 ignore(s), 0 corrige(s)"; Ranges = "2" },
    @{ Nom = "banc"; Fichier = $valide; Tmp = $null; Banc = $true;
       Attendu = "lu, 5 repris, 0 ignore(s), 0 corrige(s)"; Ranges = "2" }
)

$date = Get-Date -Format "yyyy-MM-dd"
$lignes = @()
$ecarts = 0
$numero = 0
foreach ($e in $essais) {
    $numero++
    $fichier = Join-Path $dossier "$($e.Nom).txt"
    if ($null -ne $e.Fichier) { $e.Fichier | Set-Content $fichier -Encoding ASCII }
    if ($null -ne $e.Tmp) { $e.Tmp | Set-Content "$fichier.tmp" -Encoding ASCII }
    Write-Host "Essai $numero sur 7 : $($e.Nom), quelques secondes, ne touchez a rien..." -ForegroundColor Green

    if (Test-Path "mesures_sortie.txt") { Remove-Item "mesures_sortie.txt" }
    $env:MASALLE_EXIT = "60"
    $env:NK_VK_MAILBOX = "1"
    $env:VR18_PIECE = $fichier
    if ($e.Banc) { $env:VR18_PIECE_BANC = "1" } else { Remove-Item Env:VR18_PIECE_BANC -ErrorAction SilentlyContinue }
    Remove-Item Env:VR18_PIECE_NEUVE, Env:VR18_MONO, Env:VR18_YEUX, Env:VR18_COPIE -ErrorAction SilentlyContinue
    $p = Start-Process -FilePath $exe.FullName -WorkingDirectory $PSScriptRoot -Wait -PassThru
    Remove-Item Env:MASALLE_EXIT, Env:NK_VK_MAILBOX, Env:VR18_PIECE, Env:VR18_PIECE_BANC -ErrorAction SilentlyContinue

    $v = @{}
    if (Test-Path "mesures_sortie.txt") {
        foreach ($ligne in Get-Content "mesures_sortie.txt") {
            if ($ligne -match "^([a-z_0-9]+)=(.*)$") { $v[$Matches[1]] = $Matches[2] }
        }
    }
    # Le chemin, entre parentheses a la fin, n'est pas compare.
    $obtenu = "$($v['piece_chargement'])" -replace " \([^()]*\)$", ""
    $ranges = "$($v['piece_ranges_au_depart'])"
    $ok = ($obtenu -eq $e.Attendu) -and ($ranges -eq $e.Ranges) -and ($p.ExitCode -eq 0)
    if (-not $ok) { $ecarts++ }
    $verdict = if ($ok) { "OK" } else { "ECART" }
    $lignes += "| $Prenom | $date | $($e.Nom) | $($e.Attendu) ; $($e.Ranges) range(s) | $obtenu ; $ranges range(s) | $($p.ExitCode) | $verdict |"
    if ($e.Banc) {
        $lignes += ""
        $lignes += "Banc d'ecriture : $($v['piece_banc'])"
    }
}
$lignes += ""
$lignes += "Essais : $($essais.Count - $ecarts) OK, $ecarts ECART(S)."
$lignes | Set-Content "ma_ligne_tests_s5.txt" -Encoding UTF8

Write-Host "`nA recopier dans MESURES.md (fichier src\ma_ligne_tests_s5.txt) :" -ForegroundColor Green
$lignes
