#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPROMISSOS 50
#define TAM_STR         128

/* Cores ANSI */
#define RST  "\033[0m"
#define RED  "\033[1;31m"
#define GRN  "\033[1;32m"
#define YLW  "\033[1;33m"
#define BLU  "\033[1;34m"
#define MAG  "\033[1;35m"
#define CYN  "\033[1;36m"
#define WHT  "\033[1;37m"

typedef enum {
    REUNIAO = 0, MEDICO, PESSOAL, TRABALHO, OUTRO
} Categoria;

typedef struct {
    int  id;
    char titulo[TAM_STR];
    char descricao[TAM_STR];
    int  dia, mes, ano;
    int  hora, minuto;
    Categoria categoria;
    int  concluido;
} Compromisso;

static Compromisso agenda[MAX_COMPROMISSOS];
static int total = 0;
static int proximo_id = 1;

/* ---------- Utilitários ---------- */

const char* cor_categoria(Categoria c) {
    switch (c) {
        case REUNIAO:  return BLU;
        case MEDICO:   return RED;
        case PESSOAL:  return GRN;
        case TRABALHO: return YLW;
        default:       return WHT;
    }
}

const char* nome_categoria(Categoria c) {
    const char* nomes[] = {
        "Reunião", "Médico", "Pessoal", "Trabalho", "Outro"
    };
    return nomes[c];
}

void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ler_linha(char *buf, int tam) {
    fgets(buf, tam, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

int data_valida(int d, int m, int a) {
    int dias[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0)
        dias[2] = 29;
    return m >= 1 && m <= 12 && d >= 1 && d <= dias[m];
}

/* ---------- Banner ---------- */

void banner() {
    printf("\n"
    MAG "  ╔══════════════════════════════════════╗\n"
        "  ║  " CYN "📅  AGENDA DE COMPROMISSOS  📅  " MAG "  ║\n"
        "  ╚══════════════════════════════════════╝\n" RST);

    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    printf("  " YLW "Hoje: %02d/%02d/%04d  %02d:%02d\n\n" RST,
           t->tm_mday, t->tm_mon+1, t->tm_year+1900,
           t->tm_hour, t->tm_min);
}

/* ---------- Listar ---------- */

void listar_compromissos() {
    limpar_tela();
    banner();

    if (total == 0) {
        printf("  " YLW "Nenhum compromisso cadastrado.\n\n" RST);
        return;
    }

    printf("  %-4s %-20s %-10s %-6s %-10s %-8s\n",
           "ID", "Título", "Data", "Hora", "Categoria", "Status");
    printf("  %-4s %-20s %-10s %-6s %-10s %-8s\n",
           "──", "──────────────────", "──────────",
           "──────", "──────────", "──────");

    for (int i = 0; i < total; i++) {
        Compromisso *c = &agenda[i];
        const char *cor = c->concluido ? GRN : cor_categoria(c->categoria);
        const char *status = c->concluido ? "✔ Feito" : "◌ Aberto";
        printf("  %s%-4d %-20.20s %02d/%02d/%04d %02d:%02d  %-10s %s%s\n" RST,
               cor, c->id, c->titulo,
               c->dia, c->mes, c->ano, c->hora, c->minuto,
               nome_categoria(c->categoria), cor, status);
    }
    printf("\n  Total: %d compromisso(s)\n\n", total);
}

/* ---------- Adicionar ---------- */

void adicionar_compromisso() {
    if (total >= MAX_COMPROMISSOS) {
        printf(RED "  Agenda cheia!\n" RST);
        return;
    }

    Compromisso *c = &agenda[total];
    memset(c, 0, sizeof(Compromisso));
    c->id = proximo_id++;

    printf(CYN "\n  ── Novo Compromisso ──\n\n" RST);

    printf("  Título: ");
    ler_linha(c->titulo, TAM_STR);
    if (strlen(c->titulo) == 0) {
        printf(RED "  Título obrigatório. Cancelado.\n" RST);
        return;
    }

    printf("  Descrição: ");
    ler_linha(c->descricao, TAM_STR);

    do {
        printf("  Data (dd mm aaaa): ");
        scanf("%d %d %d", &c->dia, &c->mes, &c->ano);
        if (!data_valida(c->dia, c->mes, c->ano))
            printf(RED "  Data inválida, tente novamente.\n" RST);
    } while (!data_valida(c->dia, c->mes, c->ano));

    do {
        printf("  Hora (hh mm): ");
        scanf("%d %d", &c->hora, &c->minuto);
    } while (c->hora < 0 || c->hora > 23 || c->minuto < 0 || c->minuto > 59);
    while (getchar() != '\n');

    printf("  Categoria:\n"
           "    [0] Reunião  [1] Médico  [2] Pessoal\n"
           "    [3] Trabalho [4] Outro\n"
           "  Escolha: ");
    int cat = 0;
    scanf("%d", &cat);
    while (getchar() != '\n');
    if (cat < 0 || cat > 4) cat = 4;
    c->categoria = (Categoria)cat;

    total++;
    printf(GRN "\n  ✔ Compromisso #%d adicionado com sucesso!\n\n" RST, c->id);
}

/* ---------- Concluir ---------- */

void concluir_compromisso() {
    listar_compromissos();
    if (total == 0) return;

    printf("  ID para marcar como concluído (0 = cancelar): ");
    int id;
    scanf("%d", &id);
    while (getchar() != '\n');
    if (id == 0) return;

    for (int i = 0; i < total; i++) {
        if (agenda[i].id == id) {
            agenda[i].concluido = 1;
            printf(GRN "  ✔ Compromisso #%d concluído!\n\n" RST, id);
            return;
        }
    }
    printf(RED "  ID não encontrado.\n\n" RST);
}

/* ---------- Remover ---------- */

void remover_compromisso() {
    listar_compromissos();
    if (total == 0) return;

    printf("  ID para remover (0 = cancelar): ");
    int id;
    scanf("%d", &id);
    while (getchar() != '\n');
    if (id == 0) return;

    for (int i = 0; i < total; i++) {
        if (agenda[i].id == id) {
            memmove(&agenda[i], &agenda[i+1],
                    (total - i - 1) * sizeof(Compromisso));
            total--;
            printf(RED "  🗑  Compromisso #%d removido.\n\n" RST, id);
            return;
        }
    }
    printf(RED "  ID não encontrado.\n\n" RST);
}

/* ---------- Buscar ---------- */

void buscar_compromisso() {
    char termo[TAM_STR];
    printf("  Buscar por título: ");
    ler_linha(termo, TAM_STR);
    int encontrou = 0;

    for (int i = 0; i < total; i++) {
        if (strstr(agenda[i].titulo, termo)) {
            Compromisso *c = &agenda[i];
            const char *cor = cor_categoria(c->categoria);
            printf("  %s[#%d] %s — %02d/%02d/%04d %02d:%02d (%s)%s\n",
                   cor, c->id, c->titulo,
                   c->dia, c->mes, c->ano, c->hora, c->minuto,
                   nome_categoria(c->categoria), RST);
            if (strlen(c->descricao))
                printf("       %s\n", c->descricao);
            encontrou++;
        }
    }
    if (!encontrou)
        printf(YLW "  Nenhum resultado para \"%s\".\n" RST, termo);
    printf("\n");
}

/* ---------- Estatísticas ---------- */

void estatisticas() {
    limpar_tela();
    banner();
    printf(CYN "  ── Estatísticas ──\n\n" RST);

    int concluidos = 0, por_cat[5] = {0};
    for (int i = 0; i < total; i++) {
        if (agenda[i].concluido) concluidos++;
        por_cat[agenda[i].categoria]++;
    }

    printf("  Total de compromissos : %d\n", total);
    printf(GRN "  Concluídos            : %d\n" RST, concluidos);
    printf(YLW "  Em aberto             : %d\n\n" RST, total - concluidos);

    printf("  Por categoria:\n");
    const char *cats[] = {
        "Reunião","Médico","Pessoal","Trabalho","Outro"
    };
    Categoria ordem[] = {REUNIAO, MEDICO, PESSOAL, TRABALHO, OUTRO};
    for (int i = 0; i < 5; i++) {
        const char *cor = cor_categoria(ordem[i]);
        int n = por_cat[ordem[i]];
        printf("  %s  %-10s : %d" RST, cor, cats[i], n);
        for (int j = 0; j < n; j++) printf(" ▓");
        printf("\n");
    }
    printf("\n");
}

/* ---------- Menu principal ---------- */

void menu() {
    limpar_tela();
    banner();
    printf(
        WHT "  [1]" RST " 📋 Listar compromissos\n"
        WHT "  [2]" RST " ➕ Adicionar compromisso\n"
        WHT "  [3]" RST " ✔  Marcar como concluído\n"
        WHT "  [4]" RST " 🗑  Remover compromisso\n"
        WHT "  [5]" RST " 🔍 Buscar por título\n"
        WHT "  [6]" RST " 📊 Estatísticas\n"
        WHT "  [0]" RST " 🚪 Sair\n\n"
        MAG "  Escolha: " RST
    );
}

int main() {
    int opcao;
    do {
        menu();
        scanf("%d", &opcao);
        while (getchar() != '\n');

        switch (opcao) {
            case 1: listar_compromissos(); break;
            case 2: adicionar_compromisso(); break;
            case 3: concluir_compromisso(); break;
            case 4: remover_compromisso(); break;
            case 5: buscar_compromisso(); break;
            case 6: estatisticas(); break;
            case 0:
                printf(GRN "\n  Até logo! 👋\n\n" RST);
                break;
            default:
                printf(RED "  Opção inválida.\n" RST);
        }

        if (opcao != 0) {
            printf("  Pressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 0);
    return 0;
}