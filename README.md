# 2627_ENSEA_ProgSyst_NOICI_WOELFFEL

Bien le bonjour à vous ! Nous sommes de retour pour un nouveau TP et donc un nouveau compte rendu !

Dans ce compte rendu, vous trouverez : 
- Du code ainsi que ces explications détaillées
- De magnifiques captures d'écran pour illustrer notre avancée au cours du TP
- Certainement quelques erreurs car n'oublions pas nous sommes le TP des surdoués en informatique : Justine et Amélie !

| Table des matières  |
|:-:|
|1. Objectifs|
|2. Question 1|
|3. Question 2|
|4. Question 3|
|5. Question 4|  
|6. Question 5|
|7. Question 6|
|8. Question 7|
|9. Question 8|
|10. Question 9|
|11. Conclusion|

## Objectifs

L'objectif de ce TP en 2 séances est de créer un micro shell, qui s'appelle enseash et qui doit servir à lancer des commandes
et à afficher des informations sur leur exécution.

## Question 1

Pour créer un micro shell, nous avons commencé par insérer le makefile utilisé en TD (ou plus exactement Mr Papazoglou nous l'a fait). Ainsi lors de la compilation dans le terminal, les warnings sont affichés dans tout les fichiers .c, cela permet aussi de clean c'est à dire de supprimer tout les objets sans toucher aux fichier sources (.c, .h).

Pour la partie code, il faut tout d'abord créer une fonction main qui prend en argument un entier argc et un pointeur argv. Ainsi c'est dans cette fonction que l'on va écrire les messages de bienvenue. Comme demandé dans le TD nous n'utilisons pas "prinf" mais "write".

La fonction write est définie comme suit : write(int fd, const void buf[count], size_t count), dans le TP nous avons décidé de créer deux variables : const char *welcome_message_line (message de bienvenue) et const char *prompt (pour afficher "ensash" au début de chaque execution dans le terminal). Ainsi nous pouvons remplir la fonction write avec :
write (STDOUT_FILENO, welcome_message_line,strlen(welcome_message_line));

- STDOUT_FILENO = sortie standard vers laquelle serra envoyé le message lors de l'execution
- welcome_message_line = chaine de caractères à afficher
- strlen(welcome_message_line) = réccupère la longueur de la chaine de caractère.

Enfin pour complier il faut taper "make" dans le terminal puis "./q1" pour executer le fichier q1.c.

## Question 2 & 3

<u>Pour la question 3 :</u>

Il falait pouvoir exit enseash avec les commandes "ctrl D" et "exit". Pour cela nous avons utilisé un if. Le if compare les 4 premiers caractères de n'importe quelle chaîne avec la chaîne de caractère "exit" mais aussi elle compare à la commande correspondant au code hexadécimal "\x04" qui correspond à la commande clavier Ctrl D. Si cette condition est vraie, alors on sort de enseash.

<u>Pour la question 2 :</u>

Il nous était demandé de réexecuter la ligne write(prompt) si on appuyait sur espace ("\n" dans le code). 

Puis il fallait pouvoir executer un programme puis revenir sur le programme enseash. Pour cela on prend le programme fortune. De même que pour la question 3, on compare n'importe quelle chaine de caractère à  la chaine "fortune" et si il y a un match, alors il y a execution du programme fortune. Avec la commande execlp(). Cependant cette commande lance l'execution du programme sans revenir automatiquement à enseash à la fin. 

Grâce à un fork(), après l'execution de fortune (enfant de enseash qui meurt après son execution (c'est bien glauque tout ça...)), on retourne auprès de enseash (parent de fortune) avec un write(STDOUT_FILENO, buffer, strlen(buffer)); dans le else. 

## Question 4  

Nous avons pu correctement afficher que le programme s'est bien fini (lorsqu'il est fini) et qu'il a été kill (lorsqu'il est kill).

<img width="819" height="181" alt="Screenshot From 2026-12-10 11-37-31" src="https://github.com/user-attachments/assets/af302d67-a1e5-4a00-8491-aec460ea7d1d" />

Nous avons demandé à l'IA de nous aider à comprendre le waitip et à l'integrer correctement dans notre code. Elle nous également permit de comprendre le WIFEXIT, nous avons cependant repris le code des slides de cours.

Pour le moment nous avons seulement des "exit : 0" car nous avons uniquement des commandes simples, peut être réussirons-nous à faire apparaitre le "exit : 9" lors de la prochaine séance.

C'est fini pour cette séance !  Nous avons hâte de vous rettrouver pour la suite !

Rebonjour ! Nous revoilà repartis pour une nouvelle aventure !

📑 Petit tips ! Si le message d'erreur "no such file directory" apparait, il faut suivre attentivement ces étapes : 

- copier le chemin d'accès du fichier à complier
- taper dans le terminal "cd dir [chemin d'accès]" (-> cela permet de dire à la machine où se trouve le fichier lors de la compilation)

## Question 5

Les ajouts dans notre code par rapport au code de la question 4 :

- clock_gettime permet de reccupérer le temps 
- structure en if qui permet de reccupérer le temps d'execution du programme si le code de sortie de fortune est lancé (WIFEXITED) 
- nous avons également remarqué que dans notre code, les temps étaient mesurés en ns (nanosecondes) et pas en ms (milisecondes), nous avons donc (par échec de conversion en ms) décidé de garder les temps en ns.

📑 Petit tips ! Pour créer un nouveau code, on peut utiliser la commande git : "cp q5.c q6.c". cp permet de dupliquer le premier argument et de le renommer comme le deuxième argument.

Voici une magnifique capture d'écran de notre avancement : 

<img width="464" height="143" alt="Screenshot From 2026-12-14 09-17-20" src="https://github.com/user-attachments/assets/9f0599d8-ac12-4ea4-a4c9-4d096cacf723" />

## Question 6

Pour la question 6, nous avons simplement repris le même code que pour l'invocation du programme fortune. Nous avons cependant changé le if pour un elsif. Voici le code :

```
// Pour la question 6, on reprend le teste de la commande fortune mais on remplace le test de la commande par hostname -i
        //hostaname -i
        if(strncmp(buffer, "hostname -i", 11) == 0){
            pid_t pid = fork();
            if(pid == -1){
                perror("fork");
                exit(EXIT_FAILURE);
            }
            else if(pid == 0){
                execlp("hostname", "hostname", "-i", NULL);
                perror("execlp");
                exit(EXIT_FAILURE);
            }
            else{
                waitpid(pid, &status, 0);
            }
        }
```

Lors d'un test, nous avons soudainement vu apparaitre un code d'exit diffrérent (hummmm... bizzare bizzare): [exit : 4]. 

<img width="606" height="314" alt="Screenshot From 2026-12-14 11-02-09" src="https://github.com/user-attachments/assets/000a7a13-d203-4601-8a9a-e1c6aaf307de" />

Après passage du professeur encadrant, nous nous devions de changer notre code. En effet, notre code n'était pas fonctionnel, il ne marchait que pour "hostname -i" et pas pour d'autres commandes alors que la question nous demandait de généraliser un code qui irait comparer une chaine de caractères avec celles liéées à chaque programmes. Nous avons donc commencé par récupérer la défintion de chaque "-..." ("-a", "i", etc..), mais nous n'arrivions pas à faire quoi que ce soit de ces arguments.

Nous avons finalement opté pour une aide technologico-cosmique (alias Copilote). Ce qu'il nous a permit de comprendre et de résoudre :

- Nous lançions deux fois fortune, une première fois sans argument avant le traitement générique puis une deuxième fois. Nous avons donc retiré ce doublon et les programmes "hostname -i" et "fortune -s osfortune", passent maintenant par le même execvp (ce qui veut dire qu'ils ne sont executés qu'une seule fois en même temps)
- De plus il y avait une erreur sur l'index i qui n'était pas remis à zero à chaque saisie
- Grâce à Copilote notre code s'est amélioré, la structure est plus claire (code plus propre)
- Il a également réussi à régler le problème du ctrl D qui ne fonctionnait pas
- Les temps d'executions qui étaient en ns et qui sont maientenat en ms

Nous avons compilé et executé le programme et la commande "hostname -i" fonctionne mais pas le "fortune -s "osfortune" car c'est un programme qu'il faut importer (comme fortune auparavant).

Vous trouverez dans les fichiers du git les codes et voici donc une illustration photo de la bonne execution du code : 

<img width="515" height="144" alt="Screenshot From 2026-12-14 11-39-00" src="https://github.com/user-attachments/assets/00e44d58-aebf-40ec-af28-b6eb565fd1b1" />

Nous avons, comme vous pouvez le voir ci-dessus, des temps d'éxecution en ms et non en ns, ce qui semble cohérent.

## Conclusion

Nous sommes arrivées à la fin du temps imparti. En conclusion, nous pouvons dire que nous avons appris beaucoup de choses !









