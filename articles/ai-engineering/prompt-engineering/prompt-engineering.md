# Prompt engineering : formuler une demande que l’on peut évaluer

- **Créé le :** 30 novembre 2026
- **Dernière mise à jour :** 11 décembre 2026
- **Séries :** AI engineering — 1/5 ; Prompt engineering — 1/4
- **Rédaction :** avec l’aide de l’IA
- [Retour au README du dépôt](../../../README.md)

Un prompt n’est pas une formule magique. C’est l’instruction — ou l’ensemble d’instructions — fournie à un modèle de langage (LLM, de l’anglais *large language model*) pour lui demander une tâche. L’ingénierie des prompts (*prompt engineering*) consiste à concevoir et améliorer ces instructions pour obtenir un résultat qui répond à un besoin défini.

Cette première partie de la série se concentre sur le prompt lui-même. Elle ne remplace pas le travail sur les informations mises à la disposition du modèle ni sur l’environnement qui encadre un agent :

- [0. Introduction à la série](../ai-engineering-introduction.md)
- [2. Context engineering](../context-engineering/context-engineering.md)
- [3. Harness engineering](../harness-engineering/harness-engineering.md)
- [4. Comparaison des trois approches](../prompt-context-harness-engineering.md)
- [5. Retours d’équipe pour les agents et compétences d’IA](../feedback-agents-ia-equipe.md)

## Parcours : prompt engineering

Cet article est aussi l’introduction d’une série consacrée à la conception et à la vérification des instructions :

1. **Introduction : formuler une demande que l’on peut évaluer** — cet article.
2. [Concevoir un prompt comme un contrat vérifiable](prompt-contrats-et-evaluation.md).
3. [Tester les prompts, instructions, compétences et agents en Markdown](tester-fichiers-agents-ia.md).
4. [Revoir les changements d’une IA sans transformer l’humain en tampon](revoir-changements-ia.md).

## Partir du résultat attendu

Avant de modifier une consigne, il faut savoir ce qui compterait comme une bonne réponse. Une demande comme « résume ce document » laisse ouvertes plusieurs questions : pour quel lecteur, avec quelle longueur, quel niveau de détail et dans quel format ?

### Neuf points à rendre explicites

Voici une grille pratique pour préparer une demande et vérifier son résultat. Elle ne décrit pas neuf paragraphes à imposer à chaque prompt : les tests et la revue humaine doivent surtout être organisés dans le travail réel.

| Point | Ce qu’il faut préciser | Exemple : comparer deux versions d’une spécification |
|---|---|---|
| **Résultat attendu** | Le livrable ou le comportement observable, et son destinataire. | Préparer pour l’équipe une liste des changements d’exigences, sans réécrire le texte. |
| **Contexte fourni** | Les informations accessibles, leur provenance et leur version. | Fournir les deux versions identifiées, le lecteur visé et le glossaire applicable. |
| **Contraintes** | Le périmètre, les invariants et les actions interdites. | Ne pas modifier les fichiers ni compléter une exigence absente. |
| **Format** | L’organisation de la réponse, indépendamment de sa justesse. | Un tableau : passage initial, passage modifié, effet, question ouverte. |
| **Incertitude** | Comment signaler une limite et quand demander une décision. | Si une version manque, signaler que la comparaison est impossible ; ne pas la reconstruire. |
| **Exemples** | Une ou quelques paires entrée/résultat qui lèvent une ambiguïté. | « Peut » devient « doit » : obligation renforcée ; une reformulation équivalente ne doit pas être présentée comme une nouvelle exigence. |
| **Critères d’acceptation** | Les conditions qui permettent d’accepter ou de refuser le travail. | Chaque changement signalé est étayé par les deux passages ; aucune obligation modifiée dans les cas de référence n’est omise. |
| **Tests représentatifs** | Les cas et le protocole qui confrontent le résultat aux critères. | Tester une obligation modifiée, une reformulation et une version absente ; garder des cas distincts des exemples du prompt. |
| **Revue humaine** | Qui examine quoi, avec quelle preuve et quel pouvoir de décision. | Une personne responsable des exigences vérifie les passages, recherche les omissions et tranche les ambiguïtés avant intégration. |

**Trois distinctions à garder :** le format dit comment présenter, pas si le contenu est vrai ; un critère définit la réussite, un test cherche à l’observer ; un exemple guide le modèle, un cas d’évaluation réservé mesure son comportement sur une entrée qui n’a pas servi à l’ajuster.

Tout n’a pas besoin d’être répété dans chaque demande. Les instructions stables peuvent être séparées de la tâche ponctuelle, à condition de rester cohérentes et faciles à retrouver. Le [contrat vérifiable](prompt-contrats-et-evaluation.md) développe ces choix ; le [guide quotidien](prompt-engineering-guide-pratique.md) les applique à une correction de logiciel.

## Donner des consignes lisibles

Des instructions directes et non contradictoires sont généralement plus faciles à suivre qu’un long texte qui mélange objectifs, contexte et exemples. On peut séparer visuellement ces éléments ou utiliser une structure explicite lorsque le format le permet.

Un exemple de réponse peut clarifier une convention difficile à décrire, comme le ton, la granularité ou les champs d’un résultat. Il doit toutefois être représentatif : un exemple ambigu ou incorrect risque d’enseigner précisément le comportement que l’on voulait éviter. Des exemples ne compensent pas non plus une consigne qui ne dit pas quel résultat est souhaité.

Les techniques varient selon le modèle, la tâche et l’interface. Le [Prompt Engineering Guide](https://www.promptingguide.ai/) rassemble des méthodes et des références ; le [guide d’ingénierie des prompts d’OpenAI](https://developers.openai.com/api/docs/guides/prompt-engineering?api-mode=responses) présente notamment des techniques adaptées à ses modèles et à sa Responses API ; la [documentation d’Anthropic sur l’ingénierie des prompts](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) rappelle un préalable utile : définir des critères de succès et disposer de moyens d’évaluer le résultat avant d’optimiser le prompt.

## Réutiliser un préfixe stable avec le prompt caching

Certaines interfaces de programmation (**API**, *application programming interfaces*) peuvent réutiliser le calcul associé à un préfixe de prompt identique d’une requête à l’autre, c’est-à-dire la partie qui se trouve au début du prompt et qui reste la même dans plusieurs requêtes. Lorsqu’un modèle traite le début d’un prompt, il calcule des résultats intermédiaires qui lui permettent de tenir compte des éléments précédents. Ces résultats peuvent être conservés pour un préfixe donné. À la requête suivante, si le préfixe correspond et que les résultats sont disponibles, le fournisseur peut les réutiliser plutôt que de recalculer le préfixe.

![Deux suites de tokens partagent un préfixe : un réseau de neurones schématique traite les requêtes et réutilise, pour la seconde, les états intermédiaires conservés lors de la première.](../../images/prompt-caching.svg)

Ce mécanisme, appelé *prompt caching* (mise en cache du prompt), peut réduire le coût des **jetons** (*tokens*, unités traitées par le modèle) d’entrée et le temps de traitement. Il ne met pas la réponse en cache : le modèle traite toujours la partie nouvelle du prompt et produit une réponse adaptée à la requête. Il ne garantit pas non plus un *cache hit* (réutilisation effective d’une entrée du cache), car le fournisseur peut appliquer des règles de disponibilité, d’expiration ou de routage qui font varier son utilisation.

Pour favoriser cette réutilisation, gardez les consignes et le contexte communs au début du prompt, puis placez les éléments variables — comme la question du tour — après. Le préfixe doit rester identique et satisfaire les conditions de mise en cache du fournisseur et du modèle ; un changement dans le préfixe peut empêcher la réutilisation de la partie qui suit. La mise en cache dépend de l’API et du modèle, et ne garantit ni un résultat plus exact ni un cache hit à chaque requête.

### Ne pas confondre cache KV et cache de préfixe entre requêtes

Le **cache clé-valeur** (*key-value cache*, KV), décrit par [Hugging Face](https://huggingface.co/docs/transformers/main/en/cache_explanation), conserve des états des couches d’attention pendant l’inférence, c’est-à-dire l’exécution du modèle pour produire une réponse. Lors d’une génération jeton par jeton, ces états évitent de recalculer les clés et valeurs des jetons précédents.

Le [cache de préfixe d’OpenAI](https://developers.openai.com/api/docs/guides/prompt-caching) réutilise des états KV entre requêtes compatibles. Les mécanismes sont donc liés, mais avoir un cache KV pendant une génération ne signifie pas disposer d’un cache partagé entre appels. Ni l’un ni l’autre n’est une mémoire durable de faits sur le projet.

### Procédure : vérifier que le cache aide réellement

1. **Choisir un usage qui se répète.** Par exemple, plusieurs questions sur une même documentation approuvée. Pour une requête isolée ou un contexte qui change entièrement, ne pas ajouter de contenu uniquement pour atteindre un seuil de cache.
2. **Vérifier l’éligibilité.** Consulter pour le modèle et l’API utilisés la longueur minimale, les règles de sélection du préfixe, la durée de conservation et les tarifs de lecture et d’écriture éventuels. Vérifier aussi que la conservation est autorisée pour ces données.
3. **Observer le contexte réellement envoyé.** Le texte visible dans l’éditeur ne suffit pas : chez OpenAI, les définitions et l’ordre des outils, les messages et certains réglages peuvent participer au préfixe rendu. Retirer un horodatage décoratif qui change à chaque appel peut aider ; conserver en revanche toute version ou date nécessaire à la justesse.
4. **Comparer une référence et une variante.** Garder les mêmes cas, modèle, outils et critères ; ne changer que l’organisation du contexte. Observer le premier appel puis plusieurs réutilisations dans des conditions documentées. Ne pas qualifier un appel de « sans cache » sans preuve dans les compteurs.
5. **Relever les bonnes mesures.** Pour chaque appel, conserver les jetons d’entrée, de sortie, les lectures et écritures de cache exposées, la durée totale et, si disponible, le délai avant le premier jeton. Un compteur absent reste inconnu. Suivre les conventions du fournisseur pour ne pas additionner deux fois les mêmes jetons.
6. **Décider sur le coût par tâche réussie.** Inclure le premier appel, les reprises, les sous-agents et les autres coûts applicables. Garder la variante seulement si la qualité reste acceptable et si le coût ou la durée s’améliore. Un taux de cache plus élevé, seul, ne démontre pas un gain.

En cas de faible réutilisation, chercher la première divergence du préfixe, puis vérifier les conditions du fournisseur ; ne pas conclure automatiquement à un mauvais prompt. Le [guide de mesure des jetons et de la mémoire](../context-engineering/mesurer-tokens-memoire-agents.md) explique les compteurs et les outils de diagnostic disponibles. Ces règles d’API ont été vérifiées le **2 décembre 2026** ; les seuils et tarifs doivent être relus au moment de l’usage.

## Itérer avec des critères, pas au ressenti

Une réponse convaincante sur un exemple isolé ne démontre pas qu’un prompt fonctionne de manière fiable. Pour comparer deux versions, il faut les essayer sur plusieurs cas représentatifs : cas ordinaires, entrées incomplètes, formulations différentes et cas limites importants pour l’usage.

On peut alors examiner des critères tels que l’exactitude, le respect du format, la couverture des informations demandées et la capacité à reconnaître l’incertitude. Une modification qui améliore un cas peut en dégrader un autre ; il est donc utile de conserver un petit jeu de tests et de comparer les résultats.

![Boucle d’amélioration : définir les critères et les cas de test, rédiger le prompt, le tester et évaluer les réponses ; modifier le prompt et recommencer si les critères ne sont pas atteints.](../../images/iteration-prompt.svg)

L’évaluation aide aussi à déterminer si le prompt est réellement le problème. La documentation d’Anthropic souligne que tous les échecs ne se corrigent pas par une consigne différente : le choix du modèle ou d’autres éléments du système peuvent être plus déterminants pour certains critères, comme le coût ou la latence.

## Ce que le prompt ne peut pas faire

Un prompt ne rend pas vraies les informations fournies, ne garantit pas une réponse correcte et ne donne pas au modèle une connaissance implicite du projet. Ajouter des paragraphes toujours plus longs peut masquer la tâche ou créer des consignes concurrentes. Si le modèle manque de données, il faut peut-être améliorer leur sélection ou leur récupération ; si l’agent agit de façon risquée, une phrase supplémentaire ne remplace pas des permissions et des contrôles adaptés.

L’ingénierie des prompts reste donc un outil important, mais elle traite une partie du problème : la formulation des instructions. La sélection du contexte et l’encadrement de l’exécution sont les sujets des deux volets suivants.

## Sources

- [Prompt Engineering Guide](https://www.promptingguide.ai/) — techniques, ressources et limites de l’ingénierie des prompts.
- [Prompt engineering — OpenAI](https://developers.openai.com/api/docs/guides/prompt-engineering?api-mode=responses) — techniques adaptées aux modèles et à la Responses API d’OpenAI.
- [Prompt engineering overview — Anthropic](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) — critères de succès, évaluation et choix de la bonne solution.
- [Prompt caching — OpenAI](https://developers.openai.com/api/docs/guides/prompt-caching) — fonctionnement, préfixes réutilisables et bénéfices possibles de la mise en cache.
- [How caching works — Hugging Face](https://huggingface.co/docs/transformers/main/en/cache_explanation) — résultats intermédiaires et mise en cache par couche d’attention.

Sources revérifiées le 11 décembre 2026. La grille et la procédure sont des propositions pratiques, pas des résultats mesurés ici. Les conseils propres à un modèle peuvent évoluer avec ses versions et sa documentation.

## Historique des mises à jour

- 2026-11-30 — Création de l'article.
- 2026-12-01 — Ajout du parcours de la série sur les prompts, les tests et la revue.
- 2026-12-02 — Explicitation des neuf points d’une demande vérifiable ; distinction des caches et procédure de mesure des gains.
- 2026-12-11 — Ajout du guide d’ingénierie des prompts d’OpenAI.
