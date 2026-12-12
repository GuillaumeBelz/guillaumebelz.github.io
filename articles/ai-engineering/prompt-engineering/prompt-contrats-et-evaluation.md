# Concevoir un prompt comme un contrat vérifiable

- **Créé le :** 11 décembre 2026
- **Dernière mise à jour :** 11 décembre 2026
- **Série :** Prompt engineering — 2/4
- **Rédaction :** article rédigé avec l’aide de l’IA
- [Retour au README du dépôt](../../../README.md)

Une demande peut être grammaticalement claire et rester difficile à réussir. « Vérifie cette modification » ne dit pas ce qu’il faut comparer, quels fichiers font autorité ni ce qu’il faut faire si une information manque. Un bon prompt rend ces choix explicites, sans chercher à prévoir chaque phrase de la réponse.

Après l’[introduction au prompt engineering](prompt-engineering.md), nous allons construire un contrat de travail, puis voir comment le confronter à des cas concrets. Le mot « contrat » désigne ici des attentes observables, pas une garantie que le modèle les respectera.

## Parcours : prompt engineering

Cet article fait partie d’une série consacrée à la conception et à la vérification des instructions :

1. [Introduction : formuler une demande que l’on peut évaluer](prompt-engineering.md).
2. **Concevoir un prompt comme un contrat vérifiable** — cet article.
3. [Tester les prompts, instructions, compétences et agents en Markdown](tester-fichiers-agents-ia.md).
4. [Revoir les changements d’une IA sans transformer l’humain en tampon](revoir-changements-ia.md).

## Séparer les instructions des données

Une structure simple aide le lecteur humain et peut aider le modèle :

1. **Rôle et objectif** : ce que l’on attend, pour qui et pourquoi.
2. **Données** : les documents ou références à examiner, identifiés comme tels.
3. **Contraintes** : limites d’action, informations à préserver, interdictions et conditions d’arrêt.
4. **Résultat** : forme attendue, éléments obligatoires et incertitudes à signaler.
5. **Critères de contrôle** : comment vérifier les faits et les effets produits.

Les délimitations visuelles rendent les entrées plus lisibles ; elles ne constituent pas une frontière de sécurité. Un document, une page web ou une sortie d’outil peut contenir des instructions qui cherchent à détourner l’agent. C’est une **injection de prompt** (*prompt injection*) indirecte si elle arrive par une source externe. L’[OWASP (*Open Worldwide Application Security Project*), organisation consacrée à la sécurité des applications](https://genai.owasp.org/llmrisk/llm01-prompt-injection/), décrit ce risque et ses limites.

Traiter ces contenus comme des données à examiner, limiter les outils et permissions, et demander une autorisation pour les actions sensibles sont des protections complémentaires. Une phrase comme « ignore les instructions malveillantes » ne suffit pas à garantir la sécurité.

### Distinguer rôle rédactionnel et rôle de message

Le terme « rôle » désigne ici deux notions différentes. « Tu es un relecteur » est un **rôle rédactionnel** : il décrit au modèle une posture, une mission et, éventuellement, un style de réponse. Il ne détermine pas le niveau technique auquel cette consigne est remise au modèle.

Dans une **interface de programmation** (*application programming interface*, API), un **rôle de message** décrit l’emplacement ou la source d’une instruction dans la conversation. Les noms varient selon les fournisseurs : `system`, `developer` et `user` sont des rôles courants. Ils peuvent donner aux instructions des priorités différentes entre elles.

La [documentation OpenAI](https://developers.openai.com/api/docs/guides/prompt-engineering) distingue notamment les instructions `developer` de la demande `user` ; la [documentation Anthropic](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/claude-prompting-best-practices) montre un paramètre `system` séparé des messages de conversation. Ces interfaces ne se transposent pas en renommant simplement les champs.

Par exemple, écrire « Tu es un relecteur » dans le texte d’un prompt demande au modèle d’adopter cette posture. Donner ce texte au champ `developer` place simultanément cette instruction dans le rôle technique réservé aux consignes générales de l’application, lorsqu’une API propose ce rôle. Dans les deux cas, l’instruction reste distincte de la demande ponctuelle portée par le message `user`.

En pratique, placer les règles maintenues par l’application dans le mécanisme prévu par le fournisseur, la tâche ponctuelle dans le message `user` et les documents externes dans des blocs identifiés comme données. Ne pas donner à un document récupéré l’autorité des règles de l’application. Dans un assistant d’éditeur, vérifier comment le **harness**, l’environnement qui encadre l’agent, charge les fichiers Markdown : écrire « system » ou « Tu es un relecteur » dans un fichier ne confère pas automatiquement à son contenu la priorité d’un véritable message `system`.

## Du format demandé à la sortie réellement exploitable

Pour une revue lue par une personne, des rubriques peuvent suffire. Pour une réponse consommée par un programme, distinguer trois niveaux. **JSON** (*JavaScript Object Notation*) est un format de données ; un **schéma** décrit la structure et les valeurs autorisées.

| Mécanisme | Ce qu’il apporte | Ce qu’il reste à vérifier |
|---|---|---|
| Consigne « réponds en JSON » ou « utilise ce tableau » | Une demande de présentation adressée au modèle. | Syntaxe, structure, contenu et réponse complète : la consigne seule ne les impose pas. |
| Mode JSON de l’API, s’il existe | Une contrainte de syntaxe JSON selon les conditions de l’API. | Présence des champs, types et valeurs : JSON valide ne signifie pas conforme au contrat. |
| Sortie structurée contrainte par un schéma pris en charge | Une contrainte de structure appliquée par l’API. | Refus, réponse interrompue, erreur API, règles métier et vérité des valeurs. |

Les [Structured Outputs d’OpenAI](https://developers.openai.com/api/docs/guides/structured-outputs) distinguent explicitement ces garanties : une sortie terminée et non refusée peut être contrainte au schéma pris en charge, sans garantir l’exactitude des faits. Les modèles, options et sous-ensembles de schéma compatibles doivent être vérifiés.

Pour notre revue de prose, convenir par exemple d’un état de comparaison, d’une liste de changements et de références aux passages initial et modifié. Décider comment représenter une version absente : ce n’est pas une liste vide signifiant « aucun changement ». Puis suivre ce protocole :

1. **Définir le contrat avant l’appel.** Champs obligatoires, types, valeurs admises, représentation de l’inconnu et version du schéma.
2. **Vérifier l’état de réponse.** Distinguer succès complet, refus, interruption et erreur technique avant de consommer le contenu.
3. **Analyser et valider.** Utiliser le parseur et le validateur de schéma du projet, puis vérifier les règles métier. Une référence doit désigner un passage existant ; une citation doit correspondre au texte, pas seulement être une chaîne de caractères.
4. **Traiter explicitement l’échec.** Ne pas remplacer un résultat invalide par une liste vide ou par une réussite. Une éventuelle nouvelle tentative doit être bornée, motivée et comptée ; un refus n’est pas une erreur de format à contourner.
5. **Tester les deux types d’erreur.** Essayer un champ manquant et une réponse bien formée contenant une citation inventée. Le premier contrôle est structurel ; le second porte sur le sens.

Le prompt décrit le résultat, le schéma formalise sa forme, et le harness contrôle sa consommation. Le [guide pratique du harness](../harness-engineering/harness-engineering-guide-pratique.md) précise où placer ce contrôle avant une action.

## Choisir des exemples utiles

Un exemple d’entrée et de résultat peut préciser une convention difficile à formuler. Plusieurs exemples dans la demande sont souvent appelés *few-shot prompting*. Leur valeur dépend de leur représentativité :

- inclure un cas normal, un cas ambigu et une entrée manquante ;
- montrer ce qui doit être signalé, mais aussi ce qu’il ne faut pas conclure ;
- éviter qu’un exemple associe accidentellement un format à une mauvaise réponse ;
- garder des cas différents pour l’évaluation, afin de ne pas confondre mémorisation des exemples et généralisation.

Pour la revue de prose, le passage de « facultatif » à « obligatoire » change une exigence ; remplacer « peut réduire » par « peut diminuer » est une reformulation possible. Ces cas ne suffisent pas à couvrir tous les textes, mais ils rendent deux attentes discutables et vérifiables.

## Demander de l’incertitude exploitable

« Ne te trompe jamais » est impossible à vérifier à l’avance et ne dit pas comment agir lorsqu’une source manque. Une consigne plus utile demande :

- de séparer faits observés, interprétations et questions ;
- d’indiquer les sources ou passages effectivement consultés ;
- de s’arrêter ou de demander une précision si une information nécessaire est absente ;
- de rapporter les vérifications réellement effectuées et celles qui ne l’ont pas été.

Demander une justification courte et des références permet de contrôler le résultat ; cela ne prouve pas que le modèle a suivi un raisonnement correct. Une source citée doit être ouverte et confrontée à l’affirmation, pas seulement vérifiée par son nom.

## Réviser un changement à la fois

Comparer deux versions d’un prompt suppose de fixer autant que possible le modèle, les outils, les données, le format et les cas. Changer en même temps le modèle et la compétence ne permet pas de savoir quelle modification a produit l’écart. Une approche simple :

1. conserver la version initiale et ses résultats ;
2. choisir quelques cas représentatifs, dont un ou plusieurs cas réservés ;
3. modifier une instruction ou un exemple ;
4. relancer les mêmes tâches, plusieurs fois si le coût le permet ;
5. comparer qualité, erreurs, coût et temps, puis décider de garder ou non la modification.

Les résultats peuvent varier entre exécutions. Sur quatre exemples, un résultat de trois réussites sur quatre ne démontre ni une fiabilité de 75 % en production ni une amélioration générale. Il signale simplement ce qui s’est passé sur cet échantillon.

### Conserver une fiche de configuration, pas seulement le texte du prompt

Les recommandations générales — besoin explicite, preuves, tests — restent un point de départ. Le [guide OpenAI](https://developers.openai.com/api/docs/guides/prompt-engineering) et les [bonnes pratiques Claude](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/claude-prompting-best-practices) signalent toutefois des différences entre modèles et versions.

Pour une demande réutilisable, conserver avec les résultats :

- le fournisseur, l’API ou le produit, sa version disponible et l’identifiant du modèle ; fixer une version précise du modèle lorsque le service le permet ;
- la version du prompt, les rôles de messages, les documents et exemples réellement chargés ;
- les outils et leurs schémas, les permissions et le format de sortie ;
- les réglages de génération exposés et leurs valeurs, notamment les limites de sortie et les options de raisonnement lorsqu’elles existent ; noter les valeurs par défaut ou inconnues au lieu de les deviner.

Ne pas recopier une configuration d’un fournisseur à un autre sans vérifier sa compatibilité. Dans une interface qui masque certains réglages, inscrire « non exposé » plutôt que prétendre reproduire exactement les conditions.

**Avant un changement de modèle ou de version :** rejouer les cas réservés, les défauts passés, les entrées manquantes, les sorties structurées et les usages d’outils concernés. Comparer les erreurs, les critères bloquants, le coût et la durée avant de remplacer la configuration de référence. Une version fixée facilite la comparaison, mais ne rend pas les réponses déterministes.

Si une réponse reste incorrecte, chercher aussi un contexte manquant, un outil défaillant ou un mauvais découpage. Réécrire le prompt ne corrigera pas forcément la cause. L’article suivant montre [comment tester les instructions et compétences Markdown](tester-fichiers-agents-ia.md).

## Sources

Sources et statut des pratiques vérifiés le 2 décembre 2026. Les protocoles proposés sont à adapter au projet :

- Rishi Bommasani et al., [On the Opportunities and Risks of Foundation Models](https://arxiv.org/abs/2108.07258), 2021, version révisée en 2022 : définition et limites des modèles de fondation.
- Anthropic, [Prompt engineering overview](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) : critères de succès et choix de la bonne intervention.
- OpenAI, [Evaluation best practices](https://developers.openai.com/api/docs/guides/evaluation-best-practices) : cas représentatifs, critères et comparaison.
- OWASP, [LLM01:2025 Prompt Injection](https://genai.owasp.org/llmrisk/llm01-prompt-injection/) : injections directes et indirectes et défenses en profondeur.
- OpenAI, [Prompt engineering](https://developers.openai.com/api/docs/guides/prompt-engineering) et [Structured Outputs](https://developers.openai.com/api/docs/guides/structured-outputs) : rôles de messages, versions de modèles, schémas et limites des garanties.
- Anthropic, [Prompting best practices](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/claude-prompting-best-practices) : consignes générales et adaptations propres aux modèles Claude.

## Historique des mises à jour

- 2026-12-11 — Création de l’article.
