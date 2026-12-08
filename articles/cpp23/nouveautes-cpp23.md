# Les nouveautés de C++23 : une sélection

- **Créé le :** 29 novembre 2026
- **Rédaction :** avec l’aide de l’IA
- [Retour au README du dépôt](../../README.md)

C++23 est une révision majeure du langage qui succède à C++20 : elle accompagne un style de programmation déjà établi autour des concepts, des coroutines, des formats et des vues de plages. Cette révision apporte des améliorations plus ciblées que C++20 : elle simplifie certains idiomes du langage, facilite l’écriture des erreurs typées et enrichit la bibliothèque standard avec des abstractions telles que `std::mdspan` ou `std::print`.

Le présent article est une sélection pratique, et non un inventaire exhaustif du standard. Chaque fonctionnalité indiquée est marquée C++23, sa bibliographie renvoie vers cppreference ou vers les propositions ISO/IEC, et les exemples complets sont placés dans un dossier dédié.

## Comment lire les exemples

Les fonctionnalités présentées sont ajoutées en C++23. Elles ne sont pas forcément disponibles dans toutes les versions de compilateur ou toutes les implémentations de la bibliothèque standard. La prise en charge du langage peut précéder celle de la bibliothèque : un exemple peut donc passer l’analyse avec `-std=c++23` tout en échouer lors de l’inclusion d’un en-tête.

## Langage

### `if consteval`

`if consteval` choisit une branche selon que la fonction est appelée dans un contexte nécessitant une évaluation constante. Il permet à une fonction `constexpr` de prendre un chemin différent lors du calcul à la compilation et lors de son exécution normale.

À la différence de `if constexpr`, qui teste une expression constante écrite par le programmeur, `if consteval` interroge directement le contexte d’évaluation. On peut aussi employer `if not consteval` pour exprimer explicitement l’autre chemin ([proposition P1938R3](https://wg21.link/P1938R3)).

[Référence sur `if` et `if consteval`](https://en.cppreference.com/w/cpp/language/if)

Une fonction `constexpr` (susceptible d’être évaluée à la compilation lorsque les conditions le permettent) peut ainsi choisir son chemin :

```cpp
constexpr bool evaluated_at_compile_time()
{
    if consteval
    {
        return true;
    }
    else
    {
        return false;
    }
}
```

[Code complet](../exemples/cpp23/fondamentaux.cpp)

### Paramètre objet explicite (« deducing this »)

Une fonction membre peut déclarer explicitement son paramètre objet, généralement écrit `this auto&& self`. Cette fonctionnalité, appelée *deducing this*, permet de factoriser les variantes d’une fonction selon que l’objet est constant, mutable ou temporaire.

Une lambda peut également recevoir un paramètre objet explicite. Dans l’exemple suivant, le lambda se transmet lui-même à l’expression récursive ; il n’a plus besoin d’une variable externe ou d’un modèle séparé ([proposition P0847R7](https://wg21.link/P0847R7)).

[Référence sur les fonctions membres à paramètre objet explicite](https://en.cppreference.com/w/cpp/language/member_functions#Explicit_object_member_functions)

```cpp
constexpr auto factorial = [](this auto&& self, unsigned int value) -> unsigned long long
{
    return value < 2 ? 1ULL : value * self(value - 1);
};
```

[Code complet](../exemples/cpp23/deducing_this.cpp)

### Indices multidimensionnels avec `operator[]`

Un opérateur d’indexation surchargé peut recevoir plusieurs arguments depuis C++23. Une structure représentant une matrice peut ainsi s’écrire avec une notation telle que `matrice[ligne, colonne]` ([proposition P2128R6](https://wg21.link/P2128R6)).

Avant C++23, une virgule dans les crochets était l’opérateur virgule : seule la dernière expression servait d’indice. Cet idiome pouvait produire des effets de bord inattendus ou appeler un opérateur avec un seul argument. La nouvelle syntaxe transmet tous les indices à `operator[]`.

[Référence sur les opérateurs du langage](https://en.cppreference.com/w/cpp/language/operators)

L’opérateur reçoit ici les deux indices, et l’appel les place entre une seule paire de crochets :

```cpp
constexpr int& operator[](std::size_t row, std::size_t column) noexcept
{
    return values_[row * 2 + column];
}

matrix[1, 0] = 42;
```

[Code complet](../exemples/cpp23/fondamentaux.cpp)

Dans le programme complet, l’expression passée à `assert` est entourée de parenthèses supplémentaires : une macro peut interpréter les virgules avant que l’expression ne soit analysée comme du C++.

## Bibliothèque standard

### `std::expected`

`std::expected<T, E>` représente soit une valeur de type `T`, soit une erreur de type `E`. Il offre un moyen explicite de transmettre un résultat ou un échec sans imposer une exception pour ce chemin de retour ([proposition P0323R12](https://wg21.link/P0323R12)). La spécialisation `std::expected<void, E>` représente une réussite sans valeur associée.

Voir l’article détaillé sur [`std::expected<void, Error>`](../expected-void.md).

L’exemple suivant distingue une valeur entière valide, une entrée malformée et une valeur hors capacité :

```cpp
std::expected<int, ParseError> parse_integer(std::string_view text)
{
    int value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);

    if (error == std::errc::result_out_of_range)
    {
        return std::unexpected{ParseError::out_of_range};
    }

    if (error != std::errc{} || end != text.data() + text.size())
    {
        return std::unexpected{ParseError::invalid_integer};
    }

    return value;
}
```

[Code complet](../exemples/cpp23/expected_parse.cpp)

### `std::print` et `std::println`

Les fonctions `std::print` et `std::println`, déclarées dans `<print>`, écrivent du texte formaté directement vers la sortie standard. `std::println` ajoute automatiquement un saut de ligne. Elles complètent les flux `iostream` avec une syntaxe de formatage inspirée de `<format>` ([cppreference — fonctions d’affichage](https://en.cppreference.com/w/cpp/io/print)).

Les fonctions acceptent aussi une spécification de format, avec des arguments vérifiés à la compilation par `std::format_string` :

```cpp
std::print("C++{} : ", 23);
std::println("{} x {} = {}", 6, 7, 42);
```

[Code complet](../exemples/cpp23/print_formatted.cpp)

### Vues de plages : `std::views::zip`

Une *plage* (*range*) est une séquence parcourable d’éléments ; une *vue* (*view*) présente les éléments d’une séquence sans posséder nécessairement leurs données. `std::views::zip` parcourt plusieurs plages ensemble et associe leurs éléments de même position ([proposition P2321R2](https://wg21.link/P2321R2)).

[Référence sur `std::views::zip`](https://en.cppreference.com/w/cpp/ranges/zip_view)

Cette boucle associe les éléments deux à deux ; elle s’arrête lorsque la plage la plus courte est épuisée :

```cpp
int dot_product{};
for (const auto [lhs, rhs] : std::views::zip(left, right))
{
    dot_product += lhs * rhs;
}
```

[Code complet](../exemples/cpp23/zip_ranges.cpp)

### `std::mdspan`

`std::mdspan` est une vue non propriétaire sur des données disposées en une ou plusieurs dimensions. Il sépare l’accès aux éléments de leur stockage : une même séquence peut être interprétée comme une matrice ou comme une autre structure multidimensionnelle, sans copie ni transfert de possession ([proposition P0009R18](https://wg21.link/P0009R18)).

[Référence sur `std::mdspan`](https://en.cppreference.com/w/cpp/container/mdspan)

La vue ne possède pas le tableau : modifier un élément via `matrix` modifie le stockage d’origine. Le plan de mémoire par défaut est `std::layout_right`, donc les indices avancent avec la dernière dimension en premier.

```cpp
std::array<int, 6> storage{};
using MatrixView = std::mdspan<int, std::extents<std::size_t, 2, 3>>;
MatrixView matrix{storage.data()};

matrix[1, 2] = 42;
assert(storage[5] == 42);
```

[Code complet](../exemples/cpp23/mdspan_matrix.cpp)

### `std::to_underlying`

`std::to_underlying` convertit une valeur d’énumération vers son type entier sous-jacent. Cette fonction rend l’intention explicite et évite d’écrire soi-même un `static_cast` vers le type correspondant ([proposition P1682R3](https://wg21.link/P1682R3)).

[Référence sur `std::to_underlying`](https://en.cppreference.com/w/cpp/utility/to_underlying)

La conversion vers le type entier sous-jacent devient explicite :

```cpp
constexpr auto write_value = std::to_underlying(Permission::write);
static_assert(write_value == 2);
```

[Code complet](../exemples/cpp23/fondamentaux.cpp)

## Autres ajouts utiles

Une sélection de C++23 ne doit pas laisser croire que les nouveautés se limitent aux sections précédentes. Parmi les autres ajouts fréquemment utiles :

- `import std;` introduit l’importation modulaire de la bibliothèque standard. Le standard fournit les modules `std` et `std.compat`, mais leur disponibilité dépend du compilateur, de la bibliothèque standard et de la chaîne de compilation.
- `std::flat_map`, `std::flat_set`, `std::flat_multimap` et `std::flat_multiset` offrent des interfaces de conteneurs associatifs fondées sur des séquences contiguës. Ils peuvent être utiles lorsque la densité mémoire et les parcours sont plus importants que l’invalidation des éléments lors des modifications.
- `std::stacktrace` représente une trace des appels à l’exécution et peut être liée à des symboles sources. Selon la plate-forme et le compilateur, l’activation des symboles de débogage ou une option de liaison peut être nécessaire.
- `std::generator` fournit un générateur basé sur les coroutines introduites en C++20.
- `std::ranges::to` construit un conteneur à partir d’une vue ou d’une autre plage.
- `std::spanstream`, `std::ispanstream` et `std::ospanstream` offrent des flux entrants, sortants ou bidirectionnels sur un `std::span` existant.
- Les améliorations des fonctions mathématiques `constexpr`, des lambdas et des méthodes membres de conteneurs ajoutent des capacités utiles, mais leur support doit être vérifié avec la toolchain visée.

Ces informations et les listes plus détaillées sont disponibles dans le panorama C++23 de cppreference, ainsi que dans les fiches C++ Stories consacrées au [langage](https://www.cppstories.com/2024/cpp23_lang/) et à la [bibliothèque](https://www.cppstories.com/2024/cpp23_lib/).

## Conférences recommandées

Les conférences suivantes sont utiles pour comprendre les usages des nouveautés et leurs compromis :

- [How C++23 Changes the Way We Write Code — Timur Doumler, CppCon 2022](https://youtu.be/eD-ceG-oByA) : présente notamment les paramètres objets explicites, `std::expected`, `std::mdspan` et les fonctions d’affichage.
- [C++23: An Overview of Almost All New and Updated Features — Marc Gregoire, CppCon 2023](https://www.youtube.com/watch?v=Cttb8vMuq-Y) : propose un panorama général du langage et de la bibliothèque standard.
- [The Important Parts of C++23 — Jason Turner, C++ Weekly épisode 419](https://youtu.be/N2HG___9QFI) : sélection subjective des changements que l’auteur juge particulièrement utiles, avec des réserves sur les outils disponibles au moment de l’enregistrement.

Pour une comparaison actuelle, consultez toujours les tableaux de support du compilateur au lieu de déduire la disponibilité uniquement de la date d’une vidéo.

## Communauté francophone

C++FrUG est un lieu d’échange sur les évolutions futures du C++. La communauté compte des personnes impliquées dans le comité de standardisation.

[Rejoindre C++FrUG sur Discord](https://discord.gg/YAgc4BsWVd).

## Disponibilité et vérification

La publication d’une fonctionnalité dans le standard ne garantit pas sa disponibilité dans chaque compilateur et chaque bibliothèque standard. Il faut vérifier séparément le support du langage et celui de la bibliothèque, puis idéalement compiler un exemple avec la chaîne d’outils ciblée.

Les six exemples complets liés dans cet article ont été compilés et exécutés sur macOS arm64 avec **Apple Clang 17.0.0** (`clang-1700.6.4.2`). Les commandes utilisées étaient :

```text
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Werror -O2 source.cpp -o executable
```

Cette validation porte sur les exemples, pas sur l’ensemble des fonctionnalités C++23 ni sur toutes les toolchains. La [page de synthèse C++23](https://en.cppreference.com/w/cpp/23) indique elle-même que son panorama peut être incomplet.

## Sources

- [Brouillon final du standard C++23 — N4950](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/n4950.pdf) — document de référence pour le texte du standard.
- [Statut de standardisation ISO C++](https://isocpp.org/std/status) — état du travail du comité après C++23.
- [Panorama C++23 — cppreference](https://en.cppreference.com/w/cpp/23) — fonctionnalités du langage et de la bibliothèque.
- [Tableau de support de C++23 — cppreference](https://en.cppreference.com/w/cpp/compiler_support/23) — état de l’implémentation selon les compilateurs.
- [C++23 Language Features and Reference Cards — C++ Stories](https://www.cppstories.com/2024/cpp23_lang/) — synthèse des fonctionnalités du langage.
- [C++23 Library Features and Reference Cards — C++ Stories](https://www.cppstories.com/2024/cpp23_lib/) — synthèse des fonctionnalités de la bibliothèque.

Les liens ont été ouverts et vérifiés le 29 novembre 2026.

## Historique des mises à jour

- 2026-11-15 — Création de l’article
