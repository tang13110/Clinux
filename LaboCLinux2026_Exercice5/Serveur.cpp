#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <string.h>
#include "protocole.h" // contient la cle et la structure d'un message

int idQ;
int pid1,pid2;

void handlerSIGINT(int);

int main()
{
  MESSAGE requete;
  pid_t destinataire;

  struct sigaction B;

  B.sa_handler = handlerSIGINT;
  sigemptyset(&B.sa_mask);
  B.sa_flags = 0;

  if((sigaction(SIGINT,&B,NULL) == -1)){
    perror("Erreur sigaction");
    exit(1);
  }

  // Creation de la file de message

  fprintf(stderr,"(SERVEUR) Creation de la file de messages\n");
  if((idQ = msgget(CLE, IPC_CREAT | 0666)) == - 1){
    perror("Serveur existant");
    exit(1);
  }

  // Attente de connexion de 2 clients
  fprintf(stderr,"(SERVEUR) Attente de connection d'un premier client...\n");
  msgrcv(idQ, &requete, sizeof(requete) - sizeof(long), 1, 0);
  pid1 = requete.expediteur;
  printf("pid1 = %d\n", pid1);

  fprintf(stderr,"(SERVEUR) Attente de connection d'un second client...\n");
  msgrcv(idQ, &requete, sizeof(requete) - sizeof(long), 1, 0);
  pid2 = requete.expediteur;
  printf("pid2 = %d\n", pid2);

  while(1) 
  {
    char MSG[80] = "(SERVEUR)";
  	fprintf(stderr,"(SERVEUR) Attente d'une requete...\n");
    msgrcv(idQ, &requete, sizeof(requete) - sizeof(long), 1, 0);

    fprintf(stderr,"(SERVEUR) Requete recue de %d : --%s--\n",requete.expediteur,requete.texte);
    destinataire = requete.expediteur;
    strcpy(requete.texte,strcat(MSG, requete.texte));

     if(destinataire == pid1){
      fprintf(stderr,"(SERVEUR) Envoi de la reponse --%s-- a %d\n",requete.texte, pid2);
      requete.expediteur = getpid();
      requete.type = (long)pid2;
      msgsnd(idQ, &requete, sizeof(requete) - sizeof(long), 0);
      kill(pid2,SIGUSR1);
    }else{
      fprintf(stderr,"(SERVEUR) Envoi de la reponse --%s-- a %d\n",requete.texte, pid1);
      requete.expediteur = getpid();
      requete.type = (long)pid1;
      msgsnd(idQ, &requete, sizeof(requete) - sizeof(long), 0);
      kill(pid1,SIGUSR1);
    }
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
///// Handlers de signaux ////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////

void handlerSIGINT(int){
  msgctl(idQ,IPC_RMID,NULL);
  exit(1);
}
