# Prompt engineering : formuler une demande que l’on peut évaluer

- **Créé le :** 30 novembre 2026
- **Série :** AI engineering — 1/5
- **Rédaction :** avec l’aide de l’IA
- [Retour au README du dépôt](../README.md)

Un prompt n’est pas une formule magique. C’est l’instruction — ou l’ensemble d’instructions — fournie à un modèle de langage (LLM, de l’anglais *large language model*) pour lui demander une tâche. L’ingénierie des prompts (*prompt engineering*) consiste à concevoir et améliorer ces instructions pour obtenir un résultat qui répond à un besoin défini.

Cette première partie de la série se concentre sur le prompt lui-même. Elle ne remplace pas le travail sur les informations mises à la disposition du modèle ni sur l’environnement qui encadre un agent :

- [0. Introduction à la série](./ai-engineering-introduction.md)
- [2. Context engineering](./context-engineering.md)
- [3. Harness engineering](./harness-engineering.md)
- [4. Comparaison des trois approches](./prompt-context-harness-engineering.md)
- [5. Retours d’équipe pour les agents et compétences d’IA](./feedback-agents-ia-equipe.md)

## Partir du résultat attendu

Avant de modifier une consigne, il faut savoir ce qui compterait comme une bonne réponse. Une demande comme « résume ce document » laisse ouvertes plusieurs questions : pour quel lecteur, avec quelle longueur, quel niveau de détail et dans quel format ?

Un prompt plus utile explicite les attentes qui changent réellement le résultat :

- **La tâche** : résumer, classer, expliquer, proposer ou transformer.
- **Le contexte immédiat** : qui va utiliser le résultat et dans quel but ?
- **Les contraintes** : éléments à conserver, à exclure ou à ne pas supposer.
- **La forme de la réponse** : texte, liste, tableau ou structure exploitable par un autre outil.
- **Le comportement en cas d’incertitude** : signaler une information manquante plutôt que l’inventer.

Tout n’a pas besoin d’être répété dans chaque demande. Les instructions stables peuvent être séparées de la tâche ponctuelle, à condition de rester cohérentes et faciles à retrouver.

## Donner des consignes lisibles

Des instructions directes et non contradictoires sont généralement plus faciles à suivre qu’un long texte qui mélange objectifs, contexte et exemples. On peut séparer visuellement ces éléments ou utiliser une structure explicite lorsque le format le permet.

Un exemple de réponse peut clarifier une convention difficile à décrire, comme le ton, la granularité ou les champs d’un résultat. Il doit toutefois être représentatif : un exemple ambigu ou incorrect risque d’enseigner précisément le comportement que l’on voulait éviter. Des exemples ne compensent pas non plus une consigne qui ne dit pas quel résultat est souhaité.

Les techniques varient selon le modèle, la tâche et l’interface. Le [Prompt Engineering Guide](https://www.promptingguide.ai/) rassemble des méthodes et des références ; la [documentation d’Anthropic sur l’ingénierie des prompts](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) rappelle un préalable utile : définir des critères de succès et disposer de moyens d’évaluer le résultat avant d’optimiser le prompt.

## Réutiliser un préfixe stable avec le prompt caching

Certaines API peuvent réutiliser le calcul associé à un préfixe de prompt identique d’une requête à l’autre, c’est-à-dire la partie qui se trouve au début du prompt et qui reste la même dans plusieurs requêtes. Lorsqu’un modèle traite le début d’un prompt, il calcule des résultats intermédiaires qui lui permettent de tenir compte des éléments précédents. Ces résultats peuvent être conservés pour un préfixe donné. À la requête suivante, si le préfixe correspond et que les résultats sont disponibles, le fournisseur peut les réutiliser plutôt que de recalculer le préfixe.

![Deux suites de tokens partagent un préfixe : un réseau de neurones schématique traite les requêtes et réutilise, pour la seconde, les états intermédiaires conservés lors de la première.](./images/prompt-caching.svg)

Ce mécanisme, appelé *prompt caching* (mise en cache du prompt), peut réduire le coût des tokens d’entrée et le temps de traitement. Il ne met pas la réponse en cache : le modèle traite toujours la partie nouvelle du prompt et produit une réponse adaptée à la requête. Il ne garantit pas non plus un cache hit (*trouve en cache*), car le fournisseur peut appliquer des règles de disponibilité, d’expiration ou de routage qui font varier son utilisation.

Pour favoriser cette réutilisation, gardez les consignes et le contexte communs au début du prompt, puis placez les éléments variables — comme la question du tour — après. Le préfixe doit rester identique et satisfaire les conditions de mise en cache du fournisseur et du modèle ; un changement dans le préfixe peut empêcher la réutilisation de la partie qui suit. La mise en cache dépend de l’API et du modèle, et ne garantit ni un résultat plus exact ni un cache hit à chaque requête.

## Itérer avec des critères, pas au ressenti

Une réponse convaincante sur un exemple isolé ne démontre pas qu’un prompt fonctionne de manière fiable. Pour comparer deux versions, il faut les essayer sur plusieurs cas représentatifs : cas ordinaires, entrées incomplètes, formulations différentes et cas limites importants pour l’usage.

On peut alors examiner des critères tels que l’exactitude, le respect du format, la couverture des informations demandées et la capacité à reconnaître l’incertitude. Une modification qui améliore un cas peut en dégrader un autre ; il est donc utile de conserver un petit jeu de tests et de comparer les résultats.

![Boucle d’amélioration : définir les critères et les cas de test, rédiger le prompt, le tester et évaluer les réponses ; modifier le prompt et recommencer si les critères ne sont pas atteints.](./images/iteration-prompt.svg)

L’évaluation aide aussi à déterminer si le prompt est réellement le problème. La documentation d’Anthropic souligne que tous les échecs ne se corrigent pas par une consigne différente : le choix du modèle ou d’autres éléments du système peuvent être plus déterminants pour certains critères, comme le coût ou la latence.

## Ce que le prompt ne peut pas faire

Un prompt ne rend pas vraies les informations fournies, ne garantit pas une réponse correcte et ne donne pas au modèle une connaissance implicite du projet. Ajouter des paragraphes toujours plus longs peut masquer la tâche ou créer des consignes concurrentes. Si le modèle manque de données, il faut peut-être améliorer leur sélection ou leur récupération ; si l’agent agit de façon risquée, une phrase supplémentaire ne remplace pas des permissions et des contrôles adaptés.

L’ingénierie des prompts reste donc un outil important, mais elle traite une partie du problème : la formulation des instructions. La sélection du contexte et l’encadrement de l’exécution sont les sujets des deux volets suivants.

## Sources

- [Prompt Engineering Guide](https://www.promptingguide.ai/) — techniques, ressources et limites de l’ingénierie des prompts.
- [Prompt engineering overview — Anthropic](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) — critères de succès, évaluation et choix de la bonne solution.
- [Prompt caching — OpenAI](https://developers.openai.com/api/docs/guides/prompt-caching) — fonctionnement, préfixes réutilisables et bénéfices possibles de la mise en cache.
- [How caching works — Hugging Face](https://huggingface.co/docs/transformers/main/en/cache_explanation) — résultats intermédiaires et mise en cache par couche d’attention.

Sources consultées le 30 novembre 2026. Les conseils propres à un modèle peuvent évoluer avec ses versions et sa documentation.

## Historique des mises à jour

- 2026-11-30 — Création de l'article.
