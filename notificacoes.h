/**
 * @file notificacoes.h
 * @brief Central de notificacoes implementada como PILHA (LIFO) encadeada.
 *
 * A interacao mais recente e empilhada por ultimo, portanto fica no TOPO
 * e e a primeira a ser exibida/lida.
 */
#ifndef NOTIFICACOES_H
#define NOTIFICACOES_H

#define MAX_NOTIF_TEXTO 120

/** Tipos de interacao que geram notificacao. */
typedef enum {
    NOTIF_CURTIDA,
    NOTIF_COMENTARIO,
    NOTIF_SEGUIDOR
} TipoNotif;

/** No da pilha: uma notificacao. */
typedef struct Notificacao {
    int id;                          /**< Identificador (ordem de chegada). */
    TipoNotif tipo;                  /**< Tipo da interacao. */
    char texto[MAX_NOTIF_TEXTO];     /**< Mensagem exibida ao usuario. */
    struct Notificacao *abaixo;      /**< Notificacao imediatamente mais antiga. */
} Notificacao;

/** Descritor da pilha. */
typedef struct {
    Notificacao *topo;  /**< Notificacao mais recente. */
    int tamanho;        /**< Quantidade de notificacoes. */
    int proximo_id;     /**< Proximo id a ser atribuido. */
} PilhaNotif;

/** Cria uma pilha vazia. @return ponteiro ou NULL se faltar memoria. */
PilhaNotif *notif_criar(void);

/** @return 1 se a pilha estiver vazia (ou NULL), 0 caso contrario. */
int notif_vazia(const PilhaNotif *p);

/** Empilha (push) uma nova notificacao no topo. @return 1 se ok, 0 se erro. */
int notif_empilhar(PilhaNotif *p, TipoNotif tipo, const char *texto);

/**
 * Desempilha (pop) a notificacao mais recente, copiando-a para 'saida'
 * (pode ser NULL se o conteudo nao interessar). O no e liberado.
 * @return 1 se removeu, 0 se a pilha estava vazia.
 */
int notif_desempilhar(PilhaNotif *p, Notificacao *saida);

/** Consulta (top) a notificacao mais recente sem remover. NULL se vazia. */
const Notificacao *notif_topo(const PilhaNotif *p);

/** Libera todos os nos e a propria pilha. */
void notif_destruir(PilhaNotif *p);

#endif /* NOTIFICACOES_H */
