#include "windowclient.h"
#include "ui_windowclient.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>

extern WindowClient *w;

#include "protocole.h"

extern char nomClient[40];
int idQ;

void HandlerSIGUSR1(int);

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
WindowClient::WindowClient(QWidget *parent):QMainWindow(parent),ui(new Ui::WindowClient)
{
  MESSAGE* B = (MESSAGE *) malloc(sizeof(MESSAGE));
  ui->setupUi(this);
  setWindowTitle(nomClient);

  fprintf(stderr,"(CLIENT %s %d) Recuperation de l'id de la file de messages\n",nomClient,getpid());
  if((idQ = msgget(CLE, 0)) == -1){
    perror("Erreur de msgget client");
  }
  printf("ID des messages : %d et le pid :%d\n",idQ, getpid());
  B->type = 1;
  B->expediteur = getpid();
  msgsnd(idQ, B, sizeof(MESSAGE) - sizeof(long), 0);
  
  struct sigaction A;

  A.sa_handler = HandlerSIGUSR1;
  sigemptyset(&A.sa_mask);
  A.sa_flags = 0;
  if((sigaction(SIGUSR1,&A,NULL) == -1)){
    perror("Erreur sigaction");
    exit(1);
  }
}

WindowClient::~WindowClient()
{
  delete ui;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
///// Fonctions utiles : ne pas modifier /////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
void WindowClient::setRecu(const char* Text)
{
  //fprintf(stderr,"---%s---\n",Text);
  if (strlen(Text) == 0)
  {
    ui->lineEditRecu->clear();
    return;
  }
  ui->lineEditRecu->setText(Text);
}

void WindowClient::setAEnvoyer(const char* Text)
{
  //fprintf(stderr,"---%s---\n",Text);
  if (strlen(Text) == 0 )
  {
    ui->lineEditEnvoyer->clear();
    return;
  }
  ui->lineEditEnvoyer->setText(Text);
}

const char* WindowClient::getAEnvoyer()
{
  if (ui->lineEditEnvoyer->text().size())
  { 
    strcpy(aEnvoyer,ui->lineEditEnvoyer->text().toStdString().c_str());
    return aEnvoyer;
  }
  return NULL;
}

const char* WindowClient::getRecu()
{
  if (ui->lineEditRecu->text().size())
  { 
    strcpy(recu,ui->lineEditRecu->text().toStdString().c_str());
    return recu;
  }
  return NULL;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
///// Fonctions clics sur les boutons ////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
void WindowClient::on_pushButtonEnvoyer_clicked()
{
  MESSAGE* M = (MESSAGE *) malloc(sizeof(MESSAGE));
  printf("Dans envoyer\n");
  M->type = 1;
  M->expediteur = getpid();
  strcpy(M->texte, getAEnvoyer());
  msgsnd(idQ, M, sizeof(MESSAGE) - sizeof(long), 0);
  free(M);
}

void WindowClient::on_pushButtonQuitter_clicked()
{
  fprintf(stderr,"Clic sur le bouton Quitter\n");
  exit(1);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
///// Handlers de signaux ////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HandlerSIGUSR1(int){
  MESSAGE* H = (MESSAGE *) malloc(sizeof(MESSAGE));
  msgrcv(idQ, H, sizeof(MESSAGE) - sizeof(long), getpid(), 0);
  w->setRecu(H->texte);
  free(H);
}
