/**
 * @file feed.c
 * @brief Implementacao do feed (lista duplamente encadeada). Ver feed.h.
 */
#include <stdlib.h>
#include <string.h>
#include "feed.h"

/** Copia ate (n-1) caracteres de origem para destino, sempre terminando com '\0'. */
static void copiar_seguro(char *destino, const char *origem, size_t n) {
    strncpy(destino, origem, n - 1);
    destino[n - 1] = '\0';
}

Feed *feed_criar(void) {
    Feed *f = (Feed *)malloc(sizeof(Feed));
    if (f == NULL) return NULL;
    f->inicio = NULL;
    f->fim = NULL;
    f->atual = NULL;
    f->tamanho = 0;
    f->proximo_id = 1;
    return f;
}

int feed_vazio(const Feed *f) {
    return f == NULL || f->tamanho == 0;
}

Post *feed_publicar(Feed *f, const char *autor, const char *texto) {
    if (f == NULL) return NULL;

    Post *novo = (Post *)malloc(sizeof(Post));
    if (novo == NULL) return NULL;

    novo->id = f->proximo_id++;
    copiar_seguro(novo->autor, autor, MAX_AUTOR);
    copiar_seguro(novo->texto, texto, MAX_TEXTO);

    /* Insercao no inicio: o novo post vira o mais novo. */
    novo->ant = NULL;
    novo->prox = f->inicio;
    if (f->inicio != NULL) {
        f->inicio->ant = novo;
    } else {
        f->fim = novo; /* lista estava vazia: tambem e o mais antigo */
    }
    f->inicio = novo;

    if (f->atual == NULL) f->atual = novo;
    f->tamanho++;
    return novo;
}

Post *feed_descer(Feed *f) {
    if (feed_vazio(f) || f->atual->prox == NULL) return NULL;
    f->atual = f->atual->prox;
    return f->atual;
}

Post *feed_subir(Feed *f) {
    if (feed_vazio(f) || f->atual->ant == NULL) return NULL;
    f->atual = f->atual->ant;
    return f->atual;
}

Post *feed_ir_para_topo(Feed *f) {
    if (feed_vazio(f)) return NULL;
    f->atual = f->inicio;
    return f->atual;
}

Post *feed_atual(const Feed *f) {
    return feed_vazio(f) ? NULL : f->atual;
}

int feed_posicao(const Feed *f) {
    if (feed_vazio(f)) return 0;
    int pos = 1;
    for (const Post *p = f->inicio; p != f->atual; p = p->prox) pos++;
    return pos;
}

int feed_remover_atual(Feed *f) {
    if (feed_vazio(f)) return 0;

    Post *rem = f->atual;

    /* Religa os vizinhos (tratando as pontas da lista). */
    if (rem->ant != NULL) rem->ant->prox = rem->prox;
    else                  f->inicio = rem->prox;

    if (rem->prox != NULL) rem->prox->ant = rem->ant;
    else                   f->fim = rem->ant;

    f->atual = (rem->prox != NULL) ? rem->prox : rem->ant;

    free(rem);
    f->tamanho--;
    return 1;
}

void feed_destruir(Feed *f) {
    if (f == NULL) return;
    Post *p = f->inicio;
    while (p != NULL) {
        Post *prox = p->prox;
        free(p);
        p = prox;
    }
    free(f);
}
