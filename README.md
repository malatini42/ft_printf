# 🖨️ ft_printf — comprendre les arguments variadiques

> Reproduire le cœur de `printf` et apprendre comment une fonction peut recevoir un nombre variable d’arguments.

![Aperçu de ft_printf](./ft_printf.png)

## 🎯 Le défi

Le projet consiste à écrire `ft_printf` en C, avec une fonction de formatage qui lit une chaîne de format, récupère les arguments grâce à `va_list` et choisit la bonne représentation à afficher.

Cette version prend en charge les conversions `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X` et `%%`. Les formats et drapeaux au-delà de ce périmètre ne sont pas promis ici.

## 🧠 Notions travaillées

- macros variadiques : `va_start`, `va_arg`, `va_end`;
- lecture et validation d’un format;
- conversions décimales et hexadécimales;
- pointeurs, chaînes nulles et valeurs limites;
- calcul du nombre de caractères produits et réutilisation de fonctions de `libft`.

## 🛠️ Compiler et vérifier

```sh
make
make test
make norminette
```

## 📅 Repère historique

Projet validé en **2021** (le README d’origine note **100 %**, le 30 septembre 2021). En **2023**, j’ai raccourci et retesté localement la version après une évolution des exigences. La capture du testeur ci-dessus appartient à cette archive.
