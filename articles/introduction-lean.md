# Lean : écrire des mathématiques que l’ordinateur peut vérifier

- **Créé le :** 14 décembre 2026
- **Dernière mise à jour :** 14 décembre 2026
- **Rédaction :** article rédigé avec l’aide de l’IA.
- [Retour au README du dépôt](../README.md)

Une démonstration mathématique n’est pas une simple suite de calculs. Elle part de définitions et d’hypothèses, puis établit une conclusion au moyen de raisonnements qui doivent être justifiés. Dans un article, beaucoup de ces étapes sont laissées au lecteur : elles sont considérées comme connues ou suffisamment évidentes.

Que se passe-t-il si l’on demande à un ordinateur de vérifier la démonstration ? Il faut lui présenter des définitions et des étapes assez précises pour qu’il puisse les contrôler. C’est le rôle d’un **assistant de preuve** comme Lean. De plus en plus de travaux mathématiques sont accompagnés d’une formalisation dans ce langage, parfois en complément d’une démonstration traditionnelle.

Cet article présente Lean 4, sa syntaxe et son utilisation, puis quelques exemples de travaux récents. Les statuts des projets et prépublications ont été vérifiés le **14 décembre 2026**.

## Lean, qu’est-ce que c’est ?

[Lean](https://lean-lang.org/learn/) est à la fois un langage de programmation fonctionnelle et un assistant de preuve. Le projet a été lancé par Leonardo de Moura en 2013 ; la version utilisée ici est **Lean 4** ([introduction officielle](https://lean-lang.org/theorem_proving_in_lean4/Introduction/)).

Un assistant de preuve permet d’exprimer une proposition mathématique, puis de construire une preuve dont la validité logique est contrôlée par la machine. En pratique, c’est un travail interactif : une personne choisit des définitions et des étapes, tandis que Lean indique ce qu’il reste à démontrer. Des outils d’automatisation peuvent compléter certaines étapes, mais Lean n’invente pas nécessairement la preuve entière.

Lean sert aussi à raisonner sur des programmes : on peut définir une fonction, exprimer une propriété de cette fonction et démontrer cette propriété. Cela relève de la **vérification formelle**, qui consiste à établir mathématiquement qu’un système satisfait une spécification explicite. Ce n’est pas la même chose que l’exécuter sur un ensemble de jeux de test.

### Une proposition est un type

L’idée centrale, souvent appelée correspondance de Curry-Howard, est de voir une proposition comme un type et une preuve comme une valeur de ce type. Pour prouver une proposition, on construit donc un objet dont Lean peut vérifier le type.

Par exemple, « si P et Q sont vraies, alors Q et P sont vraies » devient un type. Une preuve prend une preuve de `P ∧ Q` et construit une preuve de `Q ∧ P`. Le **noyau** (*kernel*) de Lean contrôle les objets de preuve produits, y compris ceux construits à l’aide de tactiques automatisées. La [documentation sur les tactiques](https://lean-lang.org/theorem_proving_in_lean4/Tactics/) explique cette distinction entre les instructions de preuve et l’objet obtenu.

Cette garantie est relative : Lean vérifie l’énoncé formel à partir de ses définitions et axiomes. Il ne sait pas, à lui seul, si cet énoncé exprime correctement la question que l’on voulait poser.

## Premiers pas en Lean 4

Le [fichier complet de l’exemple](exemples/introduction-lean/Introduction.lean) rassemble les extraits ci-dessous. Il utilise uniquement Lean 4 et sa bibliothèque de base, sans installer Mathlib.

### Définir une fonction et calculer

```lean
def double (n : Nat) : Nat := n + n

#eval double 5
```

`def` introduit une définition. L’argument `n` est de type `Nat`, celui des entiers naturels, et la fonction renvoie elle aussi un `Nat`. La commande `#eval` évalue l’expression : ici, elle affiche `10`. Cette exécution concerne un cas particulier ; elle ne prouve pas une propriété pour tous les entiers.

### Énoncer et prouver

```lean
theorem double_zero : double 0 = 0 := by
  rfl

theorem addition_commutative (a b : Nat) : a + b = b + a := by
  exact Nat.add_comm a b
```

`theorem` donne un nom et un énoncé à une preuve. Après `:= by`, on entre en mode **tactique** : une tactique est une instruction qui aide Lean à construire la preuve.

Dans le premier théorème, `rfl` conclut parce que les deux côtés se réduisent à la même expression après calcul et développement de la définition. Dans le second, `exact` fournit la preuve déjà disponible `Nat.add_comm`, appliquée à `a` et `b`. L’énoncé concerne tous les entiers naturels `a` et `b` : il ne s’agit pas seulement de vérifier quelques additions.

### Lire une preuve logique

```lean
theorem inverser_et (p q : Prop) : p ∧ q → q ∧ p := by
  intro h
  exact And.intro h.right h.left
```

`Prop` est le type des propositions ; `∧` signifie « et » et `→` signifie « implique ». La tactique `intro h` introduit l’hypothèse `h : p ∧ q`. Ses composantes `h.left` et `h.right` prouvent respectivement `p` et `q`. `And.intro` les combine dans l’ordre inverse, ce qui termine la preuve.

L’éditeur affiche le **but** restant et les hypothèses disponibles à chaque étape. C’est ce retour qui rend l’écriture interactive : on avance en réduisant les buts jusqu’à ce qu’il n’en reste plus.

### Simplifier avec une tactique

```lean
theorem double_succ (n : Nat) : double (n + 1) = double n + 2 := by
  simp [double, Nat.add_assoc, Nat.add_comm, Nat.add_left_comm]
```

Ce théorème affirme que doubler le successeur de `n` revient à ajouter deux au double de `n`. La tactique `simp` simplifie le but en utilisant notamment les règles indiquées entre crochets : la définition de `double` et des propriétés de l’addition. Elle évite d’écrire manuellement chaque réécriture, mais le résultat reste soumis au contrôle de Lean.

## Comment travaille-t-on sur une preuve ?

Un parcours typique ressemble à ceci :

1. **Modéliser** les objets : nombres, ensembles, fonctions ou structures propres au problème.
2. **Énoncer** précisément le résultat et ses hypothèses.
3. **Décomposer** la démonstration en lemmes, c’est-à-dire en résultats intermédiaires réutilisables.
4. **Construire les preuves** avec des termes explicites, des tactiques et des résultats déjà démontrés.
5. **Vérifier et partager** les fichiers, leurs dépendances et la version de Lean utilisée.

Pour les mathématiques, la bibliothèque communautaire [Mathlib](https://mathlib.org/mathlib-overview.html) fournit un grand ensemble de définitions et de résultats en algèbre, analyse, topologie et dans bien d’autres domaines. Elle évite de reconstruire chaque théorie depuis zéro. Un projet peut toutefois nécessiter des définitions ou des lemmes qui ne s’y trouvent pas encore ; les concevoir et les maintenir représente une part importante du travail.

Dans un éditeur, l’extension Lean affiche les buts et les erreurs au fil de l’écriture. La [procédure officielle d’installation](https://lean-lang.org/install/) recommande Visual Studio Code et l’extension Lean 4. Une fois Lean installé, on peut ouvrir le fichier d’exemple dans l’éditeur ou demander sa vérification depuis la racine du dépôt :

```sh
lean articles/exemples/introduction-lean/Introduction.lean
```

Les résultats de `#eval` et de `#print axioms` s’affichent dans la sortie. Une vérification réussie ne produit pas nécessairement de fichier exécutable : ici, l’objectif est notamment de contrôler les déclarations de preuve.

L’exemple a été vérifié le 14 décembre 2026 avec **Lean 4.19.0**, sur macOS ARM64, par la commande ci-dessus, sans option supplémentaire. La commande réussit, affiche `10` et indique que `double_succ` dépend de l’axiome standard `propext` ; les trois autres théorèmes ne dépendent d’aucun axiome.

## Un exemple géométrique : le théorème de Pythagore

Considérons un triangle dont les côtés partant de `O` vers `A` et de `O` vers `B` sont perpendiculaires. Le théorème de Pythagore affirme que le carré de la longueur `AB` est égal à la somme des carrés de `OA` et `OB`.

Pour l’exprimer dans Lean, représentons ces deux côtés par des vecteurs `u` et `v`. Leur **produit scalaire** est un nombre qui, dans le plan euclidien, est nul lorsque les vecteurs sont perpendiculaires. Leur **norme**, notée `‖u‖`, est leur longueur. Les longueurs des trois côtés sont donc `‖u‖`, `‖v‖` et `‖u - v‖`.

Voici une preuve pour tous les vecteurs orthogonaux d’un espace réel muni d’un produit scalaire, ce qui inclut les triangles du plan. Contrairement aux premiers exemples, celui-ci utilise Mathlib. Son [code complet](exemples/introduction-lean/Pythagore.lean) est :

```lean
import Mathlib.Analysis.InnerProductSpace.Basic

open scoped InnerProductSpace

variable {V : Type*} [NormedAddCommGroup V] [InnerProductSpace ℝ V]

theorem pythagore (u v : V) (h : ⟪u, v⟫_ℝ = 0) :
    ‖u - v‖ ^ 2 = ‖u‖ ^ 2 + ‖v‖ ^ 2 := by
  rw [norm_sub_sq_real, h]
  simp

#print axioms pythagore
```

Le fichier importe les définitions et résultats de Mathlib sur les espaces à produit scalaire. `open scoped InnerProductSpace` rend disponible la notation `⟪u, v⟫_ℝ` du produit scalaire réel. La ligne `variable` décrit le type `V` des vecteurs et les structures mathématiques nécessaires. L’hypothèse `h` exprime leur orthogonalité ; `^ 2` signifie « au carré ».

La preuve procède en deux étapes :

1. `rw` **réécrit** le carré de la norme de `u - v` avec `norm_sub_sq_real`, une identité déjà démontrée dans Mathlib : il devient le carré de `u`, moins deux fois le produit scalaire de `u` et `v`, plus le carré de `v`. La même instruction remplace ensuite ce produit scalaire par zéro grâce à `h`.
2. `simp` simplifie les termes contenant zéro et termine la preuve.

On ne redémontre donc pas ici toute la géométrie à partir des axiomes : on déduit Pythagore d’une identité générale déjà disponible. Lean vérifie cette déduction et les dépendances formelles du résultat. La [source de Mathlib 4.19.0](https://github.com/leanprover-community/mathlib4/blob/v4.19.0/Mathlib/Analysis/InnerProductSpace/Basic.lean) contient notamment cette identité ; Mathlib propose aussi des [énoncés géométriques de Pythagore](https://leanprover-community.github.io/mathlib4_docs/Mathlib/Geometry/Euclidean/Angle/Unoriented/RightAngle.html) portant directement sur des angles et des distances.

Pour essayer cet exemple, il faut un projet configuré avec Lean et Mathlib, et non seulement la bibliothèque de base utilisée précédemment. Après avoir placé le fichier dans un projet Mathlib compatible, lancez depuis ce projet :

```sh
lake env lean Pythagore.lean
```

`lake` est l’outil de gestion et de construction des projets Lean ; `lake env` fournit à Lean l’environnement et les dépendances du projet. Cette commande a été vérifiée le 14 décembre 2026 avec **Lean 4.19.0 et Mathlib 4.19.0**, sur macOS ARM64, sans option supplémentaire, en passant le chemin absolu du fichier. Elle réussit et `#print axioms` indique les trois axiomes standards `propext`, `Classical.choice` et `Quot.sound`.

## Que garantit réellement une preuve Lean ?

Une preuve acceptée est un résultat précieux, mais il faut lire sa portée avec soin :

- **L’énoncé formel doit être le bon.** Une hypothèse oubliée, une définition trop faible ou un symbole qui ne signifie pas ce que l’on croit peuvent conduire à prouver un autre résultat.
- **Les hypothèses comptent.** Un théorème peut dépendre d’axiomes, c’est-à-dire de propositions admises sans preuve dans le cadre considéré. La commande `#print axioms nom_du_theoreme`, utilisée dans le fichier d’exemple, affiche les axiomes dont dépend une déclaration, y compris par ses dépendances.
- **Une preuve peut être incomplète.** `sorry` sert de marqueur provisoire à la place d’une preuve ; Lean peut continuer avec un avertissement, mais cela ne démontre pas le résultat. `#print axioms` permet notamment de repérer une dépendance à `sorryAx`.
- **Les outils restent des logiciels.** Le noyau et les outils utilisés peuvent comporter des erreurs. Pour les preuves importantes ou issues de code non fiable, des vérifications supplémentaires et des vérificateurs indépendants peuvent être nécessaires.
- **Une preuve n’est pas automatiquement une explication.** Un texte mathématique reste utile pour présenter les idées, discuter la portée du résultat et permettre à d’autres spécialistes de l’évaluer.

La [documentation officielle sur la validation des preuves](https://lean-lang.org/doc/reference/latest/ValidatingProofs/) détaille les contrôles possibles, les axiomes et leurs limites. Elle distingue en particulier une preuve qui passe la compilation d’une vérification plus approfondie de l’énoncé, des dépendances et du contexte d’exécution.

## Des travaux mathématiques récents

Les exemples suivants illustrent des situations différentes. Une **prépublication** est un texte rendu public avant ou indépendamment d’une éventuelle publication dans une revue ; sa présence sur arXiv ne signifie pas qu’il a été évalué par les pairs. Les descriptions ci-dessous rapportent le contenu et le statut annoncés par les auteurs ou les responsables des projets, sans prétendre avoir recompilé leurs développements.

### Freiman-Ruzsa polynomial : formaliser une preuve existante

La conjecture de Marton, dans le cadre considéré ici, relie une propriété d’un ensemble de vecteurs binaires à sa structure algébrique. Après la [preuve publiée en prépublication en 2023 par Gowers, Green, Manners et Tao](https://arxiv.org/abs/2311.05762), le [projet Polynomial Freiman-Ruzsa](https://teorth.github.io/pfr/) a entrepris de la formaliser en Lean 4. Le projet indique que sa première phase est terminée, ainsi qu’une deuxième phase consacrée à des conséquences et à une amélioration d’un exposant.

L’intérêt dépasse un théorème isolé : la preuve utilise des résultats sur l’entropie de Shannon, qu’il a fallu développer dans l’environnement formel. C’est donc aussi un travail collectif de construction de bibliothèque. Ici, Lean sert principalement à formaliser une preuve mathématique déjà obtenue, puis des prolongements ; il ne faut pas confondre la date de la preuve initiale et celle des développements ultérieurs.

### Empilement de sphères : formalisation et aide de l’IA

Comment disposer des sphères identiques pour occuper le plus de place possible ? Ce problème d’**empilement de sphères** admet des solutions remarquables en dimensions 8 et 24. Dans leur [récit du projet, publié le 2 mars 2026](https://leanprover-community.github.io/blog/posts/SpherePacking-1/), les responsables décrivent la formalisation en Lean de ces résultats, des contributions humaines et l’apport d’un système d’intelligence artificielle (IA), Gauss, pour compléter des preuves.

Les responsables expliquent avoir contrôlé le code et les axiomes, tout en poursuivant le travail de révision et de restructuration pour obtenir un artefact maintenable et l’intégrer au dépôt du projet. Il s’agit de formaliser des résultats mathématiques antérieurs, pas d’attribuer à Lean ou à l’IA la découverte initiale des solutions.

### Hypothèse de Riemann : une preuve publiée sous forme de code

L’hypothèse de Riemann est une question centrale de théorie des nombres, liée à la répartition des nombres premiers. Le 20 novembre 2026, Levent Alpöge a publié une bibliothèque Lean présentant une preuve de cette hypothèse. Dans une [déclaration commune du 21 novembre](https://leanprover-community.github.io/blog/posts/riemann-hypothesis/), la Lean FRO et la Mathlib Initiative indiquent avoir vérifié l’énoncé et la preuve, notamment à l’aide de plusieurs vérificateurs indépendants.

La [page de vérification d’Andrew Sutherland au MIT](https://math.mit.edu/~drew/grh/), mise à jour le 27 novembre, détaille les contrôles et les outils utilisés. Elle décrit une preuve de plus de 17 millions de lignes de code source Lean, dont l’export a notamment été accepté par plusieurs noyaux. Cet exemple illustre à la fois la possibilité de publier une preuve sous forme de code et le travail distinct nécessaire pour vérifier que l’énoncé est bien celui attendu, contrôler les dépendances et rendre les idées mathématiques compréhensibles.

### Ensembles de sommes : une formalisation partiellement conditionnelle

Dans la [prépublication du 12 décembre 2026 sur les ensembles parfaits `B_h`](https://arxiv.org/abs/2612.20231), Austin Latour étudie des ensembles d’éléments d’un groupe où les sommes de plusieurs éléments sont distinctes. Le texte annonce notamment une classification pour `h = 3` et un résultat de finitude pour les ordres impairs fixés.

La page arXiv précise la portée de l’accompagnement en Lean 4 et Mathlib : le théorème 1.2 est formalisé sans condition supplémentaire, sous ses formes relatives aux groupes et aux pavages ; la forme « groupes » du théorème 1.3 est, elle, conditionnelle à deux résultats ou propriétés explicitement indiqués. L’existence de fichiers Lean ne signifie donc pas ici que toutes les affirmations de l’article sont formalisées sans hypothèses supplémentaires.

### Densités de Turán : un théorème et des certificats

La [prépublication de Yang Xiao et Haotian Yang du 12 décembre 2026](https://arxiv.org/abs/2612.20082) étudie des densités liées aux hypergraphes, des structures où une arête peut relier plus de deux sommets. Les auteurs annoncent un résultat de densité pour certains spectres de Turán et indiquent joindre une formalisation Lean 4 du théorème 1.1 ainsi que des certificats de calcul.

C’est un autre cas de figure : le fichier Lean accompagne un résultat annoncé dans le texte, mais la mention porte sur un théorème précis, pas nécessairement sur l’ensemble des 70 pages.

## Et l’intelligence artificielle ?

Un modèle d’IA peut proposer des étapes de preuve ou traduire une démonstration rédigée en langue naturelle vers Lean : on parle alors d’**autoformalisation**. Si la preuve produite est acceptée après les vérifications appropriées, on obtient un contrôle plus fort que la simple affirmation d’un modèle selon laquelle son raisonnement est correct.

Mais ce contrôle ne résout pas tout : il faut encore vérifier que l’énoncé formel correspond à la question initiale, examiner les hypothèses et évaluer les dépendances. Une IA peut aussi produire une preuve difficile à lire ou à maintenir. L’exemple de l’empilement de sphères montre à la fois l’intérêt de cette aide et le travail humain qui suit.

## Pour aller plus loin

- [Theorem Proving in Lean 4](https://lean-lang.org/theorem_proving_in_lean4/Introduction/) : introduction à la logique, aux preuves et aux tactiques.
- [Mathematics in Lean](https://leanprover-community.github.io/mathematics_in_lean/) : cours de formalisation mathématique avec Mathlib.
- [Installer Lean](https://lean-lang.org/install/) : installation et configuration de l’éditeur.
- [Valider une preuve Lean](https://lean-lang.org/doc/reference/latest/ValidatingProofs/) : portée des garanties et contrôles complémentaires.

Lean ne remplace ni l’invention mathématique ni la lecture critique d’une preuve. Il offre un langage commun pour exprimer précisément un résultat, en vérifier les étapes et réutiliser les connaissances accumulées. La question importante n’est pas seulement « est-ce que Lean accepte ce fichier ? », mais aussi « qu’est-ce que ce fichier démontre exactement, et à partir de quelles hypothèses ? »

## Historique des mises à jour

- 2026-12-14 — Ajout d’une preuve de Pythagore avec des vecteurs orthogonaux et Mathlib.
- 2026-12-14 — Création de l’article : présentation de Lean 4, exemple de syntaxe et sélection de travaux mathématiques récents.
