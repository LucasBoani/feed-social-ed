/**
 * @file feed.h
 * @brief Feed de posts implementado como LISTA DUPLAMENTE ENCADEADA.
 *
 * Ordem da lista: do post MAIS NOVO (inicio) ao MAIS ANTIGO (fim).
 * Um "cursor" (atual) marca o post que o usuario esta vendo:
 *   - feed_descer -> vai para o proximo (post mais antigo)
 *   - feed_subir  -> vai para o anterior (post mais novo)
 * Ambos em O(1), graças aos ponteiros ant/prox.
 */
#ifndef FEED_H
#define FEED_H

#define MAX_AUTOR 32
#define MAX_TEXTO 141

/** No da lista: um post do feed. */
typedef struct Post {
    int id;                 /**< Identificador unico do post. */
    char autor[MAX_AUTOR];  /**< Nome de quem publicou. */
    char texto[MAX_TEXTO];  /**< Conteudo (ate 140 caracteres). */
    struct Post *ant;       /**< Post mais NOVO (para cima). */
    struct Post *prox;      /**< Post mais ANTIGO (para baixo). */
} Post;

/** Descritor da lista (cabeca, cauda e cursor). */
typedef struct {
    Post *inicio;   /**< Post mais novo. */
    Post *fim;      /**< Post mais antigo. */
    Post *atual;    /**< Cursor: post em exibicao. */
    int tamanho;    /**< Quantidade de posts. */
    int proximo_id; /**< Proximo id a ser atribuido. */
} Feed;

/** Cria um feed vazio. @return ponteiro para o feed ou NULL se faltar memoria. */
Feed *feed_criar(void);

/** @return 1 se o feed estiver vazio (ou NULL), 0 caso contrario. */
int feed_vazio(const Feed *f);

/**
 * Publica um post novo NO TOPO do feed (O(1)).
 * Se o feed estava vazio, o cursor passa a apontar para ele;
 * caso contrario o cursor nao se mexe (o usuario continua onde estava).
 * @return o post criado ou NULL em caso de erro.
 */
Post *feed_publicar(Feed *f, const char *autor, const char *texto);

/**
 * Move o cursor para o post MAIS ANTIGO seguinte (rolar para baixo).
 * @return o novo post atual, ou NULL se ja estiver no fim (cursor nao muda).
 */
Post *feed_descer(Feed *f);

/**
 * Move o cursor para o post MAIS NOVO anterior (rolar para cima).
 * @return o novo post atual, ou NULL se ja estiver no topo (cursor nao muda).
 */
Post *feed_subir(Feed *f);

/** Leva o cursor ao post mais novo (equivale a "atualizar" o feed). */
Post *feed_ir_para_topo(Feed *f);

/** @return o post sob o cursor (ou NULL se o feed estiver vazio). */
Post *feed_atual(const Feed *f);

/** @return posicao (1 = mais novo) do cursor, ou 0 se vazio. Custo O(n). */
int feed_posicao(const Feed *f);

/**
 * Remove o post sob o cursor, religando os vizinhos.
 * O cursor vai para o post mais antigo seguinte (ou o mais novo, se nao houver).
 * @return 1 se removeu, 0 se o feed estava vazio.
 */
int feed_remover_atual(Feed *f);

/** Libera todos os nos e o proprio feed. */
void feed_destruir(Feed *f);

#endif /* FEED_H */
