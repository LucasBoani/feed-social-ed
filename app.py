"""
app.py - Interface web (Modalidade 2 / Desafio CPython).

O "motor" do sistema e a biblioteca em C (feed.c + notificacoes.c compilados
como libfeed.so / libfeed.dll). Este arquivo NAO guarda copia dos dados:
ele chama as funcoes em C via ctypes e le as structs direto da memoria do C,
seguindo os ponteiros ant / prox / abaixo.
"""
import atexit
import ctypes
import os
import threading

from flask import Flask, jsonify, render_template, request

# ---------------------------------------------------------------------------
# 1. Carregar a biblioteca compartilhada compilada a partir do C
# ---------------------------------------------------------------------------
BASE = os.path.dirname(os.path.abspath(__file__))
NOME_LIB = "libfeed.dll" if os.name == "nt" else "libfeed.so"
try:
    lib = ctypes.CDLL(os.path.join(BASE, NOME_LIB))
except OSError:
    raise SystemExit(f"Biblioteca {NOME_LIB} nao encontrada. Compile antes com: make lib")

MAX_AUTOR, MAX_TEXTO, MAX_NOTIF = 32, 141, 120  # iguais aos #define do C


# ---------------------------------------------------------------------------
# 2. Espelhos (em ctypes) das structs definidas em feed.h e notificacoes.h
# ---------------------------------------------------------------------------
class Post(ctypes.Structure):
    pass


Post._fields_ = [
    ("id", ctypes.c_int),
    ("autor", ctypes.c_char * MAX_AUTOR),
    ("texto", ctypes.c_char * MAX_TEXTO),
    ("ant", ctypes.POINTER(Post)),   # post mais novo
    ("prox", ctypes.POINTER(Post)),  # post mais antigo
]


class Feed(ctypes.Structure):
    _fields_ = [
        ("inicio", ctypes.POINTER(Post)),
        ("fim", ctypes.POINTER(Post)),
        ("atual", ctypes.POINTER(Post)),
        ("tamanho", ctypes.c_int),
        ("proximo_id", ctypes.c_int),
    ]


class Notificacao(ctypes.Structure):
    pass


Notificacao._fields_ = [
    ("id", ctypes.c_int),
    ("tipo", ctypes.c_int),  # enum TipoNotif
    ("texto", ctypes.c_char * MAX_NOTIF),
    ("abaixo", ctypes.POINTER(Notificacao)),
]


class PilhaNotif(ctypes.Structure):
    _fields_ = [
        ("topo", ctypes.POINTER(Notificacao)),
        ("tamanho", ctypes.c_int),
        ("proximo_id", ctypes.c_int),
    ]


NOTIF_CURTIDA, NOTIF_COMENTARIO, NOTIF_SEGUIDOR = 0, 1, 2

# ---------------------------------------------------------------------------
# 3. Assinaturas das funcoes C (tipos de argumento e de retorno)
# ---------------------------------------------------------------------------
PFeed, PPost = ctypes.POINTER(Feed), ctypes.POINTER(Post)
PPilha, PNotif = ctypes.POINTER(PilhaNotif), ctypes.POINTER(Notificacao)

lib.feed_criar.restype, lib.feed_criar.argtypes = PFeed, []
lib.feed_publicar.restype = PPost
lib.feed_publicar.argtypes = [PFeed, ctypes.c_char_p, ctypes.c_char_p]
for nome in ("feed_descer", "feed_subir", "feed_ir_para_topo", "feed_atual"):
    fn = getattr(lib, nome)
    fn.restype, fn.argtypes = PPost, [PFeed]
lib.feed_remover_atual.restype = ctypes.c_int
lib.feed_remover_atual.argtypes = [PFeed]
lib.feed_posicao.restype, lib.feed_posicao.argtypes = ctypes.c_int, [PFeed]
lib.feed_destruir.restype, lib.feed_destruir.argtypes = None, [PFeed]

lib.notif_criar.restype, lib.notif_criar.argtypes = PPilha, []
lib.notif_empilhar.restype = ctypes.c_int
lib.notif_empilhar.argtypes = [PPilha, ctypes.c_int, ctypes.c_char_p]
lib.notif_desempilhar.restype = ctypes.c_int
lib.notif_desempilhar.argtypes = [PPilha, PNotif]
lib.notif_destruir.restype, lib.notif_destruir.argtypes = None, [PPilha]

# ---------------------------------------------------------------------------
# 4. Estado: vive na memoria do C. O lock evita duas requisicoes simultaneas.
# ---------------------------------------------------------------------------
feed = lib.feed_criar()
pilha = lib.notif_criar()
trava = threading.Lock()


def cortar(texto, limite):
    """Corta em 'limite' bytes (UTF-8) sem partir um caractere no meio."""
    return texto.encode("utf-8")[:limite].decode("utf-8", "ignore").encode("utf-8")


def txt(b):
    return b.decode("utf-8", "replace")


def publicar(autor, texto):
    return lib.feed_publicar(feed, cortar(autor, MAX_AUTOR - 1), cortar(texto, MAX_TEXTO - 1))


def notificar(tipo, texto):
    return lib.notif_empilhar(pilha, tipo, cortar(texto, MAX_NOTIF - 1))


def carregar_exemplo():
    """Mesmos dados de exemplo do main.c (do mais antigo para o mais novo)."""
    for autor, texto in [
        ("ana", "Primeiro dia de ferias, finalmente!"),
        ("bruno", "Alguem sabe resolver integral por partes?"),
        ("carla", "Entreguei o artigo, que alivio."),
        ("diego", "Prova de Estrutura de Dados amanha. Fe!"),
        ("eduarda", "Listas encadeadas sao legais, sim."),
    ]:
        publicar(autor, texto)
    lib.feed_ir_para_topo(feed)
    notificar(NOTIF_SEGUIDOR, "bruno comecou a seguir voce")
    notificar(NOTIF_CURTIDA, "ana curtiu seu post #2")
    notificar(NOTIF_COMENTARIO, "carla comentou no seu post #3")


carregar_exemplo()


@atexit.register
def liberar():
    """Libera toda a memoria alocada no C (os free das funcoes destruir)."""
    lib.feed_destruir(feed)
    lib.notif_destruir(pilha)


# ---------------------------------------------------------------------------
# 5. Leitura do estado percorrendo as listas encadeadas do C
# ---------------------------------------------------------------------------
def estado(chamada="", msg=""):
    f = feed.contents
    atual_id = f.atual.contents.id if f.atual else None
    posts = []
    p = f.inicio
    while p:  # ponteiro NULL em ctypes e falso
        c = p.contents
        posts.append({
            "id": c.id,
            "autor": txt(c.autor),
            "texto": txt(c.texto),
            "ant": c.ant.contents.id if c.ant else None,
            "prox": c.prox.contents.id if c.prox else None,
            "atual": c.id == atual_id,
        })
        p = c.prox
    notifs = []
    n = pilha.contents.topo
    while n:
        c = n.contents
        notifs.append({"id": c.id, "tipo": c.tipo, "texto": txt(c.texto)})
        n = c.abaixo
    return {
        "posts": posts,
        "posicao": lib.feed_posicao(feed),
        "tamanho": f.tamanho,
        "notificacoes": notifs,
        "chamada": chamada,
        "msg": msg,
    }


# ---------------------------------------------------------------------------
# 6. Rotas Flask
# ---------------------------------------------------------------------------
app = Flask(__name__)


@app.get("/")
def index():
    return render_template("index.html")


@app.get("/api/estado")
def api_estado():
    with trava:
        return jsonify(estado())


@app.post("/api/descer")
def api_descer():
    with trava:
        ok = bool(lib.feed_descer(feed))
        return jsonify(estado("feed_descer(feed)", "" if ok else "Voce ja esta no fim do feed."))


@app.post("/api/subir")
def api_subir():
    with trava:
        ok = bool(lib.feed_subir(feed))
        return jsonify(estado("feed_subir(feed)", "" if ok else "Voce ja esta no topo do feed."))


@app.post("/api/topo")
def api_topo():
    with trava:
        lib.feed_ir_para_topo(feed)
        return jsonify(estado("feed_ir_para_topo(feed)"))


@app.post("/api/publicar")
def api_publicar():
    d = request.get_json(force=True, silent=True) or {}
    autor, texto = str(d.get("autor", "")).strip(), str(d.get("texto", "")).strip()
    if not autor or not texto:
        with trava:
            return jsonify(estado("", "Autor e texto sao obrigatorios.")), 400
    with trava:
        publicar(autor, texto)
        return jsonify(estado("feed_publicar(feed, autor, texto)", "Post publicado no topo! O cursor nao se moveu."))


@app.post("/api/remover")
def api_remover():
    with trava:
        ok = lib.feed_remover_atual(feed)
        return jsonify(estado("feed_remover_atual(feed)", "Post removido." if ok else "Feed vazio."))


@app.post("/api/interagir")
def api_interagir():
    d = request.get_json(force=True, silent=True) or {}
    tipo = int(d.get("tipo", -1))
    nome = str(d.get("nome", "")).strip() or "alguem"
    with trava:
        atual = lib.feed_atual(feed)
        if tipo == NOTIF_SEGUIDOR:
            texto = f"{nome} comecou a seguir voce"
        elif tipo in (NOTIF_CURTIDA, NOTIF_COMENTARIO) and atual:
            verbo = "curtiu" if tipo == NOTIF_CURTIDA else "comentou no"
            texto = f"{nome} {verbo} seu post #{atual.contents.id}"
        else:
            return jsonify(estado("", "Selecione um post (o feed esta vazio).")), 400
        notificar(tipo, texto)
        return jsonify(estado("notif_empilhar(pilha, tipo, texto)", "Notificacao recebida!"))


@app.post("/api/ler")
def api_ler():
    with trava:
        lida = Notificacao()
        ok = lib.notif_desempilhar(pilha, ctypes.byref(lida))
        return jsonify(estado("notif_desempilhar(pilha, &lida)",
                              f"Lida: {txt(lida.texto)}" if ok else "Nenhuma notificacao para ler."))


if __name__ == "__main__":
    # host 0.0.0.0 permite o Codespaces encaminhar a porta para o navegador
    app.run(host="0.0.0.0", port=5000, debug=False)
