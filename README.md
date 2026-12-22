# 🖨️ ft_printf · Décomposer un format en C

J’ai validé ce projet de 42 à 100 % le 30 septembre 2021. En 2023, j’ai
raccourci le code pour suivre les nouvelles consignes. Cette reprise ajoute
les options de formatage bonus et des tests qui comparent chaque octet écrit.

![Projet ft_printf à 42](ft_printf.png)

## 🎯 Ce que l’exercice apprend

Une seule chaîne décrit les arguments à lire, leur présentation et leur ordre.
Pour afficher une adresse, un entier négatif puis un mot, il faut avancer
dans la même liste d’arguments et respecter le type de chaque valeur.

```c
#include "project/includes/ft_printf.h"

int main(void)
{
    int written;

    written = ft_printf("[%#08x] [%+6d] [%-8.3s]\n", 42u, 42, "bonjour");
    return (written < 0);
}
```

```text
[0x00002a] [   +42] [bon     ]
```

Enregistrez cet exemple dans `example.c` à la racine du dépôt.

```sh
make
cc -Wall -Wextra -Werror example.c libftprintf.a -o example
./example
```

| Écriture | Effet |
| --- | --- |
| `%c`, `%s`, `%%` | Caractère, chaîne, signe pourcentage |
| `%d`, `%i`, `%u` | Entier signé ou non signé en base 10 |
| `%x`, `%X`, `%p` | Hexadécimal ou adresse |
| `%-8.3s` | Trois octets au maximum, alignés à gauche sur huit colonnes |
| `%#08x` | Préfixe `0x` pour une valeur non nulle, puis zéros et chiffres |
| `%+6d`, `% d` | Signe explicite ou espace devant un nombre positif |
| `%*.*s` | Largeur puis précision fournies par deux arguments `int` |

`make bonus` produit la même archive avec les bonus inclus. Les nombres
flottants et les modificateurs de longueur comme `%ld` restent hors périmètre.
Un format incomplet, une conversion inconnue ou une erreur d’écriture
renvoient `-1`. Les octets déjà envoyés ne peuvent pas être repris.

## 🔎 Comprendre les corrections

### Lire les arguments dans le bon ordre

```c
// Avant, avancer une copie de la liste pouvait relire le même argument.
value = va_arg(args, int);

// Après, les conversions partagent le curseur initial.
value = va_arg(*args, int);
```

La représentation de `va_list` dépend de la plateforme. Passer son adresse
aux fonctions de conversion garantit que la largeur, la précision et la
valeur consomment les arguments successifs. Le format est maintenant lu en
un seul passage. La structure décrivant une conversion est locale et ne
demande aucune allocation sur le tas.

### Comprendre la priorité des options

Avant, le programme cherchait la prochaine lettre reconnue sans interpréter
les caractères intermédiaires. Pour `%#08x`, il affichait simplement `2a`.
Le nouveau code calcule séparément le préfixe, les zéros et les espaces.

```c
// Le préfixe et les chiffres occupent déjà une partie du champ.
zeros = zero_count(f, mark, len);
spaces = f->width - mark - len - zeros;
```

Pour 42, le préfixe occupe deux octets et les chiffres deux autres.
Il reste quatre zéros. Avec une précision numérique explicite, celle-ci
détermine les zéros. Avec `-`, les espaces passent à droite.

### Compter les octets réellement écrits

```c
// Avant, un échec pouvait être compté comme une réussite.
ft_putchar(format[i]);
printed_chars++;

// Après, on avance selon le résultat de write.
written = write(1, s, n);
// Après vérification du résultat
out->count += written;
s += written;
n -= written;
```

Une interruption est réessayée. Une écriture partielle reprend au premier
octet manquant. Si la sortie est fermée ou ne progresse plus, la fonction
renvoie une erreur. Les zéros de remplissage sont envoyés par blocs.

## 🧪 Vérifier le résultat

| Commande | Vérification |
| --- | --- |
| `make test-unit` | 2 300 comparaisons de sortie, contrôles d’erreurs et simulations de `write` |
| `make test` | Tests précédents puis 1 142 cas du [testeur historique](tester/README.md), bonus inclus |
| `make coverage` | Rapport LLVM dans `coverage/index.html`, avec Clang, llvm-profdata et llvm-cov |
| `make norminette` | Style du dossier `project` avec Norminette 3.3.60 |

Le [testeur indépendant](tests/format_tests.c) compare les octets et la
valeur de retour avec `snprintf`. Un caractère nul écrit par `%c` compte
pour un octet. Une comparaison de chaînes classique s’arrêterait à cet endroit.
Pour les entrées hors contrat de la libc, le test fixe un résultat attendu
sans invoquer de comportement indéfini dans la référence.

Les conventions pour les valeurs nulles suivent macOS et Linux avec glibc.
Pour `%p`, macOS affiche `0x0` et glibc affiche `(nil)`. Pour une chaîne
nulle avec une précision inférieure à six, macOS tronque `(null)` et glibc
affiche une chaîne vide. Ces cas dépendent de la bibliothèque système.

La couverture mesure les sept fichiers C du formateur liés au testeur
indépendant. La copie historique de Libft et les testeurs sont hors de cette
mesure. La commande échoue dès qu’il manque une ligne ou une branche.

Les workflows sont manuels sur cette branche. Sous Windows, consultez
[le guide WSL 2](WINDOWS.md) pour utiliser Ubuntu. [Vidéo historique](https://youtu.be/xUZwI9Xo1_k).
