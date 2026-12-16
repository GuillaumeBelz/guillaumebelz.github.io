# Quinze coureurs, une même graine : ce que Blacklight a trouvé dans 500 publications scientifiques

- **Créé le :** 15 décembre 2026
- **Dernière mise à jour et vérification des sources :** 15 décembre 2026
- **Rédaction :** Article rédigé avec l’aide de l’intelligence artificielle (IA).
- [Retour au README du dépôt](../README.md)

Quinze coureurs disputent un contre-la-montre de 3 000 mètres. Dans la [figure 1 d’une étude publiée par *PLOS One*](https://journals.plos.org/plosone/article?id=10.1371/journal.pone.0344573), chaque point représente la consommation d’oxygène d’un athlète. Or on peut retrouver les quinze valeurs, dans l’ordre et à quatorze décimales près, sans disposer d’un seul relevé respiratoire. Il suffit de partir du nombre 42 et d’utiliser le bon générateur.

C’est l’un des cas présentés le 10 décembre 2026 par [Blacklight Science](https://blacklight.science/posts/papers-report-rng-data/). L’entreprise dit avoir examiné les données sources de plus d’un million de publications. Elle a rendu publique une [liste de 500 articles](https://blacklight.science/posts/papers-report-rng-data/data/seeded_in_paper.csv) où des valeurs présentées comme des mesures correspondent aux sorties d’un générateur, sans que Blacklight ait trouvé de mention d’une simulation dans le texte ou ses annexes. **Il s’agit de 500 signalements documentés, pas de 500 fraudes établies.** Le cas des coureurs permet de comprendre pourquoi le signal est fort, mais aussi où s’arrête la preuve.

## Refaire la courbe sans refaire la course

Un générateur *pseudo-aléatoire* produit des nombres qui ont les propriétés statistiques recherchées, mais suit une suite d’opérations déterminée. La *graine* (*seed*, en anglais) fixe le point de départ : à algorithme et appels identiques, la même graine redonne la même suite. Le nom du logiciel ne suffit pas : pour les coureurs, c’est le [générateur historique de NumPy](https://numpy.org/doc/stable/reference/random/legacy.html), une bibliothèque de calcul pour Python, qui importe.

Pour vérifier ce cas, nous sommes repartis du [classeur déposé par l’auteur sur Zenodo](https://zenodo.org/records/17702665), plutôt que de comparer deux images à l’œil. Dans la première feuille, les cellules B2 à B16 donnent la consommation d’oxygène en litres par minute, dans l’ordre des athlètes. Avec la graine 42, on tire quinze nombres selon une loi normale centrée réduite (la courbe en cloche de moyenne zéro et d’écart-type un). On multiplie chacun par 0,25, puis on ajoute 3,58. Les trois premières valeurs du classeur, arrondies ici, sont **3,70418 ; 3,54543 ; 3,74192**. Le calcul redonne ces trois valeurs et les douze suivantes. Avec Python 3.15.2 et NumPy 2.5.5, le plus grand écart absolu sur les quinze comparaisons est inférieur à **5 × 10⁻¹⁵ litre par minute**.

Ce n’est donc pas seulement la moyenne du groupe qui paraît plausible : on retrouve jusqu’à l’écart du troisième coureur par rapport au deuxième. **Ce que nous avons reproduit, c’est une colonne du classeur, pas l’expérience.** Le calcul ne dit pas si les relevés d’origine existent, si un tableau provisoire a été déposé par erreur, ni quelles conclusions résisteraient à une nouvelle analyse de ces relevés. Nous n’avons pas vérifié de la même façon les 499 autres dossiers.

## Un bon détecteur peut poser la mauvaise question

Blacklight dit avoir écarté la majorité des correspondances trouvées : certaines simulations étaient annoncées, certains nombres servaient à estimer des valeurs manquantes, d’autres à décaler des points sur un graphique pour éviter qu’ils se superposent. Ce dernier cas illustre bien la difficulté. Si dix mesures appartiennent au même groupe, le logiciel peut décaler leurs points **horizontalement** pour qu’on les voie tous. Retrouver la graine sur cet axe explique le dessin ; la retrouver sur l’axe **vertical**, censé donner la mesure de chaque personne, demande une tout autre explication.

Le [travail parallèle de Dan Elton, du Metascience Observatory](https://moreisdifferent.blog/p/detecting-random-number-generator), donne un point de comparaison. Le 10 décembre, Elton annonçait 380 articles signalés par son propre outil, dont 147 figuraient aussi dans la liste de Blacklight. Il précisait toutefois n’avoir alors examiné en détail qu’une trentaine de dossiers : un premier tri avait été fait par IA. Les deux recherches ne sont pas indépendantes au sens strict : le fondateur de Blacklight lui avait indiqué la piste et les deux hommes en avaient discuté. Le recoupement est intéressant parce que deux outils retrouvent certains des mêmes articles, pas parce que deux experts auraient validé séparément chaque dossier.

Dans sa [note méthodologique du 15 décembre](https://metascienceobservatory.org/docs/rng-false-positive-control), Elton distingue deux sortes de fausses alertes. La première est **numérique** : à force de comparer des séquences, on peut en trouver deux qui se ressemblent par hasard. La seconde porte sur **le sens de la colonne** : la correspondance est exacte, mais le logiciel a manqué la phrase qui expliquait pourquoi les valeurs étaient simulées. Durcir le seuil statistique aide contre la première erreur. Cela ne fait rien contre la seconde.

## Quand le laboratoire répond : revenir aux images

Un autre dossier montre ce qu’un signalement peut produire de concret. Comme le rapporte [l’enquête de *STAT* du 14 décembre](https://www.statnews.com/2026/12/14/science-sleuths-using-ai-flag-nobel-winner-david-baker-paper/), la liste de Blacklight comprend un article de *Nature* cosigné par David Baker. Le point important n’est pas le prestige de la signature : pour vérifier une distribution de tailles de particules, on peut remonter aux images dont elle est censée provenir.

Dans un [communiqué du 12 décembre, complété le 14](https://www.ipd.uw.edu/2026/12/statement-on-this-weeks-blacklight-findings/), Baker reconnaît des anomalies. Son équipe dit avoir **remesuré manuellement** les particules sur 67 images de microscopie électronique pour la figure 2D et met les images annotées à disposition. Elle cherche encore comment les valeurs générées par NumPy sont entrées dans la publication. Les deux démarches répondent à des questions différentes : les images permettent à un tiers de vérifier la nouvelle distribution ; elles n’expliquent pas l’origine de l’ancienne. La communication du laboratoire est une réponse au signalement, pas le rapport final de l’enquête.

## Pourquoi « 500 » n’est pas un taux de fraude

Blacklight estime que plus de 1 % des articles empiriques pourraient contenir des nombres générés présentés comme des observations. **Ce pourcentage est une extrapolation de l’entreprise**, pas le résultat d’un sondage représentatif. Le contrôle ne porte que sur les données accessibles, sous une forme exploitable, et sur les générateurs et les graines recherchés. Diviser les 500 dossiers publiés par le million d’articles examinés ne résout pas le problème : cela revient à traiter tous les cas non détectés comme des études vérifiées sans anomalie. De même, Blacklight rapporte un doublement récent de la proportion de cas détectés et avance l’IA comme explication possible. Une suite de nombres ne permet pourtant pas de savoir si une personne a écrit le calcul elle-même ou l’a demandé à un assistant.

Dans [son analyse de l’annonce](https://blog.stephenturner.us/p/post-publication-peer-review-with-ai), Stephen D. Turner souligne un paradoxe : les revues qui donnent accès aux données derrière leurs figures, comme *Nature Communications*, s’exposent davantage aux corrections que celles qui ne montrent rien. Les classer d’après le seul nombre de signalements risquerait donc de **récompenser l’opacité**. Turner propose plutôt de faire ces comparaisons *avant* publication, quand l’équipe peut encore confronter le manuscrit, les figures, le code et les données.

La distinction importe aussi pour les personnes concernées. L’[Office of Research Integrity américain](https://ori.hhs.gov/definition-research-misconduct) distingue la fabrication de données de l’erreur de bonne foi. Or ni un détecteur ni un lecteur ne peuvent déduire une intention d’une colonne de chiffres. La demande la plus utile qu’un éditeur puisse adresser à une équipe est aussi la plus précise : **« Voici les quinze valeurs que nous savons reproduire. Pouvez-vous montrer les relevés qui ont servi à les calculer ? »** La graine permet de poser cette question ; la réponse doit venir des données d’origine.

## Historique des mises à jour

- **15 décembre 2026** — Création de l’article : vérification des quinze valeurs de l’étude sur les coureurs, comparaison avec le dépistage de Dan Elton et présentation de la réponse du laboratoire de David Baker.
