/**
 * @file notificacoes.c
 * @brief Implementacao da pilha de notificacoes. Ver notificacoes.h.
 */
#include <stdlib.h>
#include <string.h>
#include "notificacoes.h"

PilhaNotif *notif_criar(void) {
    PilhaNotif *p = (PilhaNotif *)malloc(sizeof(PilhaNotif));
    if (p == NULL) return NULL;
    p->topo = NULL;
    p->tamanho = 0;
    p->proximo_id = 1;
    return p;
}

int notif_vazia(const PilhaNotif *p) {
    return p == NULL || p->topo == NULL;
}

int notif_empilhar(PilhaNotif *p, TipoNotif tipo, const char *texto) {
    if (p == NULL) return 0;

    Notificacao *n = (Notificacao *)malloc(sizeof(Notificacao));
    if (n == NULL) return 0;

    n->id = p->proximo_id++;
    n->tipo = tipo;
    strncpy(n->texto, texto, MAX_NOTIF_TEXTO - 1);
    n->texto[MAX_NOTIF_TEXTO - 1] = '\0';

    n->abaixo = p->topo; /* o antigo topo fica "embaixo" do novo */
    p->topo = n;
    p->tamanho++;
    return 1;
}

int notif_desempilhar(PilhaNotif *p, Notificacao *saida) {
    if (notif_vazia(p)) return 0;

    Notificacao *rem = p->topo;
    if (saida != NULL) {
        *saida = *rem;
        saida->abaixo = NULL; /* a copia nao deve apontar para memoria liberada */
    }
    p->topo = rem->abaixo;
    free(rem);
    p->tamanho--;
    return 1;
}

const Notificacao *notif_topo(const PilhaNotif *p) {
    return notif_vazia(p) ? NULL : p->topo;
}

void notif_destruir(PilhaNotif *p) {
    if (p == NULL) return;
    while (!notif_vazia(p)) notif_desempilhar(p, NULL);
    free(p);
}
