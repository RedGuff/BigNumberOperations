#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <limits>
#include <cctype>

using namespace std;
namespace fs = filesystem;

// =====================================================
// OPTIONS
// =====================================================

bool espacesAffichage = true;
bool espacesEnregistrement = true;

// =====================================================
// STRUCTURE
// =====================================================

struct GrandNombre
{
    vector<int> chiffres;
    bool negatif = false;
};

// =====================================================
// OUTILS GENERAUX
// =====================================================

void normaliser(GrandNombre& n)
{
    while (n.chiffres.size() > 1 && n.chiffres[0] == 0)
        n.chiffres.erase(n.chiffres.begin());

    if (n.chiffres.empty())
        n.chiffres.push_back(0);

    if (n.chiffres.size() == 1 && n.chiffres[0] == 0)
        n.negatif = false;
}

bool estZero(const GrandNombre& n)
{
    return n.chiffres.size() == 1 && n.chiffres[0] == 0;
}

GrandNombre creerNombre(int valeur)
{
    GrandNombre n;
    n.chiffres.clear();

    if (valeur < 0)
    {
        n.negatif = true;
        valeur = -valeur;
    }

    if (valeur == 0)
        n.chiffres.push_back(0);

    while (valeur > 0)
    {
        n.chiffres.push_back(valeur % 10);
        valeur /= 10;
    }

    reverse(n.chiffres.begin(), n.chiffres.end());

    return n;
}

// =====================================================
// FORMATAGE
// =====================================================

string formaterNombre(const GrandNombre& n, bool avecEspaces)
{
    string resultat;

    if (n.negatif)
        resultat += "-";

    for (size_t i = 0; i < n.chiffres.size(); i++)
    {
        if (avecEspaces && i > 0 &&
            (n.chiffres.size() - i) % 3 == 0)
            resultat += " ";

        resultat += char('0' + n.chiffres[i]);
    }

    return resultat;
}

void afficher(const GrandNombre& n)
{
    cout << formaterNombre(n, espacesAffichage) << endl;
}

// =====================================================
// LECTURE FICHIER
// =====================================================

bool lireNombre(const string& fichier, GrandNombre& n)
{
    ifstream f(fichier);

    if (!f)
    {
        cerr << "Impossible de lire le fichier : " << fichier << " !" << endl;
        return false;
    }

    string texte;
    char c;

    while (f.get(c))
    {
        if (!isspace(static_cast<unsigned char>(c)))
            texte += c;
    }

    if (f.bad())
    {
        cerr << "Erreur pendant la lecture du fichier : " << fichier << " !" << endl;
        return false;
    }

    if (texte.empty())
    {
        cerr << "Fichier " << fichier << "vide !" << endl;
        return false;
    }

    n.chiffres.clear();
    n.negatif = false;

    size_t debut = 0;

    if (texte[0] == '-')
    {
        n.negatif = true;
        debut = 1;
    }
    else if (texte[0] == '+')
        debut = 1;

    if (debut == texte.size())
    {
        cerr << "Nombre invalide !\n";
        return false;
    }

    for (size_t i = debut; i < texte.size(); i++)
    {
        if (!isdigit(static_cast<unsigned char>(texte[i])))
        {
            cerr << "Nombre invalide dans le fichier !\n";
            return false;
        }

        n.chiffres.push_back(texte[i] - '0');
    }

    normaliser(n);

    return true;
}

// =====================================================
// SAUVEGARDE
// =====================================================

bool enregistrerNombre(const GrandNombre& n)
{
    string fichier;

    cout << "\nNom du fichier de sauvegarde : ";
    cin >> fichier;

    if (fs::path(fichier).extension().empty())
        fichier += ".txt";

    if (fs::path(fichier).extension() != ".txt")
    {
        cerr << "Extension invalide !\n";
        return false;
    }

    if (fs::exists(fichier))
    {
        cout << "Ce fichier existe ! Faut-il le remplacer ? (o/n) : ";

        char reponse;
        cin >> reponse;

        if (tolower(static_cast<unsigned char>(reponse)) != 'o')
            return false;
    }

    ofstream f(fichier);

    if (!f)
    {
        cerr << "Impossible d'inscrire le fichier  : " << fichier << " !" << endl;
        return false;
    }

    f << formaterNombre(n, espacesEnregistrement);

    if (!f)
    {
        cerr << "Erreur pendant l'enregistrement du fichier : " << fichier << " !" << endl;
        return false;
    }

    cout << "Fichier inscrit : " << fichier << "." << endl;

    return true;
}

// =====================================================
// COMPARAISON ABSOLUE
// =====================================================

int comparerAbsolu(const GrandNombre& a, const GrandNombre& b)
{
    if (a.chiffres.size() > b.chiffres.size())
        return 1;

    if (a.chiffres.size() < b.chiffres.size())
        return -1;

    for (size_t i = 0; i < a.chiffres.size(); i++)
    {
        if (a.chiffres[i] > b.chiffres[i])
            return 1;

        if (a.chiffres[i] < b.chiffres[i])
            return -1;
    }

    return 0;
}

// =====================================================
// ADDITION ABSOLUE
// =====================================================

GrandNombre additionAbsolue(const GrandNombre& a, const GrandNombre& b)
{
    GrandNombre resultat;
    vector<int> temporaire;

    int retenue = 0;

    int i = static_cast<int>(a.chiffres.size()) - 1;
    int j = static_cast<int>(b.chiffres.size()) - 1;

    while (i >= 0 || j >= 0 || retenue)
    {
        int somme = retenue;

        if (i >= 0)
            somme += a.chiffres[i--];

        if (j >= 0)
            somme += b.chiffres[j--];

        temporaire.push_back(somme % 10);
        retenue = somme / 10;
    }

    reverse(temporaire.begin(), temporaire.end());

    resultat.chiffres = temporaire;

    return resultat;
}

// =====================================================
// SOUSTRACTION ABSOLUE
// a >= b
// =====================================================

GrandNombre soustractionAbsolue(const GrandNombre& a, const GrandNombre& b)
{
    GrandNombre resultat;
    vector<int> temporaire;

    int emprunt = 0;

    int i = static_cast<int>(a.chiffres.size()) - 1;
    int j = static_cast<int>(b.chiffres.size()) - 1;

    while (i >= 0)
    {
        int difference = a.chiffres[i] - emprunt;

        if (j >= 0)
            difference -= b.chiffres[j--];

        emprunt = 0;

        if (difference < 0)
        {
            difference += 10;
            emprunt = 1;
        }

        temporaire.push_back(difference);
        i--;
    }

    reverse(temporaire.begin(), temporaire.end());

    resultat.chiffres = temporaire;

    normaliser(resultat);

    return resultat;
}

// =====================================================
// ADDITION SIGNE
// =====================================================

GrandNombre addition(const GrandNombre& a, const GrandNombre& b)
{
    GrandNombre resultat;

    if (a.negatif == b.negatif)
    {
        resultat = additionAbsolue(a, b);
        resultat.negatif = a.negatif;
    }
    else
    {
        int comparaison = comparerAbsolu(a, b);

        if (comparaison >= 0)
        {
            resultat = soustractionAbsolue(a, b);
            resultat.negatif = a.negatif;
        }
        else
        {
            resultat = soustractionAbsolue(b, a);
            resultat.negatif = b.negatif;
        }
    }

    normaliser(resultat);

    return resultat;
}

// =====================================================
// SOUSTRACTION SIGNE
// =====================================================

GrandNombre soustraction(GrandNombre a, GrandNombre b)
{
    if (!estZero(b))
        b.negatif = !b.negatif;

    return addition(a, b);
}

// =====================================================
// MULTIPLICATION
// =====================================================

GrandNombre multiplication(const GrandNombre& a, const GrandNombre& b)
{
    GrandNombre resultat;

    vector<int> calcul(a.chiffres.size() + b.chiffres.size(), 0);

    for (int i = static_cast<int>(a.chiffres.size()) - 1; i >= 0; i--)
    {
        for (int j = static_cast<int>(b.chiffres.size()) - 1; j >= 0; j--)
        {
            int produit = a.chiffres[i] * b.chiffres[j];

            int position = i + j + 1;

            int somme = calcul[position] + produit;

            calcul[position] = somme % 10;

            calcul[position - 1] += somme / 10;
        }
    }

    resultat.chiffres = calcul;
    resultat.negatif = a.negatif != b.negatif;

    normaliser(resultat);

    return resultat;
}

// =====================================================
// MULTIPLICATION PAR UN CHIFFRE
// =====================================================

GrandNombre multiplierPetit(const GrandNombre& a, int b)
{
    GrandNombre resultat;

    int retenue = 0;

    vector<int> temporaire;

    for (int i = static_cast<int>(a.chiffres.size()) - 1; i >= 0; i--)
    {
        int produit = a.chiffres[i] * b + retenue;

        temporaire.push_back(produit % 10);

        retenue = produit / 10;
    }

    while (retenue > 0)
    {
        temporaire.push_back(retenue % 10);
        retenue /= 10;
    }

    reverse(temporaire.begin(), temporaire.end());

    resultat.chiffres = temporaire;

    return resultat;
}

// =====================================================
// DIVISION ABSOLUE
// Retourne quotient et reste
// =====================================================

pair<GrandNombre, GrandNombre> divisionAbsolue(
    const GrandNombre& a,
    const GrandNombre& b)
{
    GrandNombre quotient;
    GrandNombre reste;

    quotient.chiffres.clear();

    reste = creerNombre(0);

    for (int chiffre : a.chiffres)
    {
        reste.chiffres.push_back(chiffre);
        normaliser(reste);

        int q = 0;

        for (int candidat = 9; candidat >= 1; candidat--)
        {
            GrandNombre produit = multiplierPetit(b, candidat);

            if (comparerAbsolu(produit, reste) <= 0)
            {
                q = candidat;
                reste = soustractionAbsolue(reste, produit);
                break;
            }
        }

        quotient.chiffres.push_back(q);
    }

    normaliser(quotient);
    normaliser(reste);

    return {quotient, reste};
}

// =====================================================
// DIVISION EUCLIDIENNE SIGNE
// =====================================================

pair<GrandNombre, GrandNombre> division(
    const GrandNombre& a,
    const GrandNombre& b)
{
    auto [q, r] = divisionAbsolue(a, b);

    q.negatif = a.negatif != b.negatif;

    if (a.negatif && !estZero(r))
    {
        q = soustraction(q, creerNombre(b.negatif ? -1 : 1));

        r = soustractionAbsolue(
            GrandNombre{b.chiffres, false}, r);
    }

    normaliser(q);
    normaliser(r);

    return {q, r};
}

// =====================================================
// DIVISION PAR 2
// Utilisée pour les puissances
// =====================================================

int diviserParDeux(GrandNombre& n)
{
    int retenue = 0;

    for (int& chiffre : n.chiffres)
    {
        int valeur = retenue * 10 + chiffre;

        chiffre = valeur / 2;

        retenue = valeur % 2;
    }

    normaliser(n);

    return retenue;
}

// =====================================================
// PUISSANCE ENTIÈRE
// Exposant positif ou nul
// =====================================================

GrandNombre puissance(GrandNombre base, GrandNombre exposant)
{
    GrandNombre resultat = creerNombre(1);

    while (!estZero(exposant))
    {
        if (diviserParDeux(exposant) == 1)
            resultat = multiplication(resultat, base);

        if (!estZero(exposant))
            base = multiplication(base, base);
    }

    return resultat;
}

// =====================================================
// RESTE POSITIF
// =====================================================

GrandNombre modulo(const GrandNombre& a, const GrandNombre& m)
{
    GrandNombre valeur = a;
    GrandNombre module = m;

    valeur.negatif = false;
    module.negatif = false;

    auto [q, r] = divisionAbsolue(valeur, module);

    if (a.negatif && !estZero(r))
        r = soustractionAbsolue(module, r);

    return r;
}

// =====================================================
// PUISSANCE MODULAIRE
// =====================================================

GrandNombre puissanceModulaire(
    GrandNombre base,
    GrandNombre exposant,
    const GrandNombre& m)
{
    GrandNombre module = m;
    module.negatif = false;

    GrandNombre resultat = modulo(creerNombre(1), module);

    base = modulo(base, module);

    while (!estZero(exposant))
    {
        if (diviserParDeux(exposant) == 1)
            resultat = modulo(multiplication(resultat, base), module);

        if (!estZero(exposant))
            base = modulo(multiplication(base, base), module);
    }

    return resultat;
}

// =====================================================
// PGCD
// =====================================================

GrandNombre pgcd(GrandNombre a, GrandNombre b)
{
    a.negatif = false;
    b.negatif = false;

    while (!estZero(b))
    {
        auto [q, r] = divisionAbsolue(a, b);

        a = b;
        b = r;
    }

    return a;
}

// =====================================================
// EUCLIDE ETENDU
// Retourne (PGCD, X, Y)
// A*X + B*Y = PGCD
// =====================================================

struct ResultatEuclide
{
    GrandNombre pgcd;
    GrandNombre x;
    GrandNombre y;
};

ResultatEuclide euclideEtendu(
    GrandNombre a,
    GrandNombre b)
{
    GrandNombre ancienR = a;
    GrandNombre r = b;

    GrandNombre ancienS = creerNombre(1);
    GrandNombre s = creerNombre(0);

    GrandNombre ancienT = creerNombre(0);
    GrandNombre t = creerNombre(1);

    while (!estZero(r))
    {
        auto [q, reste] = division(ancienR, r);

        GrandNombre nouveauS = soustraction(
            ancienS, multiplication(q, s));

        GrandNombre nouveauT = soustraction(
            ancienT, multiplication(q, t));

        ancienR = r;
        r = reste;

        ancienS = s;
        s = nouveauS;

        ancienT = t;
        t = nouveauT;
    }

    if (ancienR.negatif)
    {
        ancienR.negatif = false;
        ancienS.negatif = !ancienS.negatif;
        ancienT.negatif = !ancienT.negatif;
    }

    return {ancienR, ancienS, ancienT};
}

// =====================================================
// FICHIERS TXT
// =====================================================

vector<string> rechercherFichiers()
{
    vector<string> fichiers;

    for (const auto& entree : fs::directory_iterator(fs::current_path()))
    {
        if (entree.is_regular_file() &&
            entree.path().extension() == ".txt")
        {
            fichiers.push_back(entree.path().filename().string());
        }
    }

    sort(fichiers.begin(), fichiers.end());

    return fichiers;
}

// =====================================================
// SELECTION D'UN NOMBRE
// =====================================================

bool selectionnerNombre(GrandNombre& nombre)
{
    vector<string> fichiers;

    try
    {
        fichiers = rechercherFichiers();
    }
    catch (const fs::filesystem_error& e)
    {
        cerr << "Erreur pendant la recherche des fichiers : "
             << e.what() << endl;
        return false;
    }

    if (fichiers.empty())
    {
        cerr << "Aucun fichier TXT disponible !\n";
        return false;
    }

    cout << "\nFichiers disponibles :\n";

    for (size_t i = 0; i < fichiers.size(); i++)
        cout << i + 1 << " - " << fichiers[i] << endl;

    cout << "\nChoix : ";

    int choix;

    if (!(cin >> choix))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    if (choix < 1 || choix > static_cast<int>(fichiers.size()))
    {
        cerr << "Selection invalide !\n";
        return false;
    }

    return lireNombre(fichiers[choix - 1], nombre);
}

// =====================================================
// PROGRAMME PRINCIPAL
// =====================================================

int main()
{
    GrandNombre a, b, m;
    GrandNombre solution, reste;

    bool solutionDisponible = false;

    int choix;

    while (true)
    {
        cout << "\n=============================================\n";
        cout <<   " CALCULATRICE SUR DE GRANDS NOMBRES ENTIERS\n";
        cout <<   "=============================================\n";

        cout << "1 - Addition\n";
        cout << "2 - Soustraction\n";
        cout << "3 - Multiplication\n";
        cout << "4 - Division euclidienne\n";
        cout << "5 - Puissance\n";
        cout << "6 - Puissance modulaire\n";
        cout << "7 - PGCD\n";
        cout << "8 - Algorithme d'Euclide étendu\n";
        cout << "9 - Enregistrer la solution\n";
        cout << "0 - Quitter\n";

        cout << "\nChoix : ";

        if (!(cin >> choix))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choix == 0)
            break;

        if (choix == 9)
        {
            if (!solutionDisponible)
            {
                cerr << "Aucune solution disponible !\n";
                continue;
            }

            enregistrerNombre(solution);
            continue;
        }

        if (choix < 1 || choix > 8)
            continue;

        cout << "\nPremier nombre :\n";

        if (!selectionnerNombre(a))
            continue;

        if (choix != 8 || true)
        {
            cout << "\nSecond nombre :\n";

            if (!selectionnerNombre(b))
                continue;
        }

        if (choix == 6)
        {
            cout << "\nModule :\n";

            if (!selectionnerNombre(m))
                continue;

            if (estZero(m))
            {
                cerr << "Le module ne peut pas être nul !\n";
                continue;
            }
        }

        switch (choix)
        {
            case 1:
                solution = addition(a, b);
                break;

            case 2:
                solution = soustraction(a, b);
                break;

            case 3:
                cout << "Attention : multiplication en cours.\n";
                solution = multiplication(a, b);
                break;

            case 4:
                if (estZero(b))
                {
                    cerr << "Division par zéro impossible !\n";
                    continue;
                }

                cout << "Attention : division en cours.\n";

                {
                    auto resultat = division(a, b);
                    solution = resultat.first;
                    reste = resultat.second;
                }

                cout << "\nQuotient :\n";
                afficher(solution);

                cout << "Reste :\n";
                afficher(reste);

                break;

            case 5:
                if (b.negatif)
                {
                    cerr << "Exposant négatif impossible dans Z !\n";
                    continue;
                }

                if (estZero(a) && estZero(b))
                {
                    cerr << "Zéro puissance zéro est indéfini !\n";
                    continue;
                }

                cout << "Attention : calcul de puissance en cours.\n";

                solution = puissance(a, b);
                break;

            case 6:
                if (b.negatif)
                {
                    cerr << "Exposant négatif impossible dans Z !\n";
                    continue;
                }

                cout << "Attention : puissance modulaire en cours.\n";

                solution = puissanceModulaire(a, b, m);
                break;

            case 7:
                cout << "Attention : calcul du PGCD en cours.\n";

                solution = pgcd(a, b);
                break;

            case 8:
                cout << "Attention : algorithme d'Euclide étendu en cours.\n";

                {
                    ResultatEuclide r = euclideEtendu(a, b);

                    solution = r.pgcd;

                    cout << "\nPGCD :\n";
                    afficher(r.pgcd);

                    cout << "Coefficient X :\n";
                    afficher(r.x);

                    cout << "Coefficient Y :\n";
                    afficher(r.y);

                    cout << "\nVérification : A*X + B*Y = PGCD\n";
                }

                break;
        }

        solutionDisponible = true;

        if (choix != 4 && choix != 8)
        {
            cout << "\nSolution :\n";
            afficher(solution);
        }
    }

    return 0;
}
