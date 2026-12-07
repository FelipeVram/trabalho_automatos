#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BLANK '_'

typedef enum {
    Q0 = 0, /* Inicio / busca proximo 'a' para casar ou detecta fim dos 'a's */
    Q1,     /* Apos marcar um 'a' como 'X', busca o primeiro 'b' disponivel */
    Q2,     /* Apos marcar um 'b' como 'Y', volta a esquerda ate o 'X' */
    Q3,     /* Ja encontrou ao menos um 'b' extra; verifica se so ha 'b' ate o fim */
    Q4,     /* Todos os 'a's casados; pula 'Y's para confirmar se sobrou algum 'b' */
    QA      /* Estado de aceitacao */
} State;

typedef struct {
    State next_state;
    char write_sym;
    int move; /* +1 para Direita (D), -1 para Esquerda (E) */
    bool defined;
} Transition;

static const char* state_name(State s) {
    switch (s) {
        case Q0: return "q0";
        case Q1: return "q1";
        case Q2: return "q2";
        case Q3: return "q3";
        case Q4: return "q4";
        case QA: return "qa";
        default: return "??";
    }
}

static int sym_index(char c) {
    switch (c) {
        case 'a':   return 0;
        case 'b':   return 1;
        case 'X':   return 2;
        case 'Y':   return 3;
        case BLANK: return 4;
        default:    return -1;
    }
}

/* Tabela de transicao deterministica delta(estado, simbolo) */
static Transition get_transition(State s, char sym) {
    static const Transition table[6][5] = {
        /*          'a'                    'b'                    'X'                    'Y'                    '_'          */
        /* Q0 */ { {Q1, 'X', +1, true},   {Q3, 'b', +1, true},   {Q0, 'X',  0, false},  {Q4, 'Y', +1, true},   {Q0, '_', 0, false} },
        /* Q1 */ { {Q1, 'a', +1, true},   {Q2, 'Y', -1, true},   {Q1, 'X',  0, false},  {Q1, 'Y', +1, true},   {Q1, '_', 0, false} },
        /* Q2 */ { {Q2, 'a', -1, true},   {Q2, 'b',  0, false},  {Q0, 'X', +1, true},   {Q2, 'Y', -1, true},   {Q2, '_', 0, false} },
        /* Q3 */ { {Q3, 'a',  0, false},  {Q3, 'b', +1, true},   {Q3, 'X',  0, false},  {Q3, 'Y',  0, false},  {QA, '_', +1, true} },
        /* Q4 */ { {Q4, 'a',  0, false},  {Q3, 'b', +1, true},   {Q4, 'X',  0, false},  {Q4, 'Y', +1, true},   {Q4, '_', 0, false} },
        /* QA */ { {QA, 'a',  0, false},  {QA, 'b',  0, false},  {QA, 'X',  0, false},  {QA, 'Y',  0, false},  {QA, '_', 0, false} }
    };

    int idx = sym_index(sym);
    if (idx < 0 || s < Q0 || s > QA) {
        Transition undef = {s, sym, 0, false};
        return undef;
    }
    return table[s][idx];
}

static void print_tape(const char *tape, size_t head, size_t used_len) {
    size_t limit = used_len;
    if (head >= limit) limit = head + 1;
    for (size_t i = 0; i < limit; i++) {
        if (i == head) {
            printf("[%c]", tape[i]);
        } else {
            printf("%c", tape[i]);
        }
    }
}

/* Le uma linha de tamanho arbitrario da entrada padrao (alocacao dinamica) */
static char* read_dynamic_line(void) {
    size_t cap = 64;
    size_t len = 0;
    char *buf = (char*)malloc(cap);
    if (!buf) return NULL;

    int ch;
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (ch == '\r') continue;
        if (len + 1 >= cap) {
            cap *= 2;
            char *tmp = (char*)realloc(buf, cap);
            if (!tmp) {
                free(buf);
                return NULL;
            }
            buf = tmp;
        }
        buf[len++] = (char)ch;
    }

    if (ch == EOF && len == 0) {
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}

bool run_turing_machine(const char *input, bool verbose) {
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        if (input[i] != 'a' && input[i] != 'b') {
            if (verbose) {
                printf("Simbolo invalido '%c' na entrada (use apenas 'a' e 'b'). REJEITA.\n", input[i]);
            }
            return false;
        }
    }

    /* Fita alocada dinamicamente, crescendo a direita conforme necessario */
    size_t cap = len + 4;
    char *tape = (char*)malloc(cap);
    if (!tape) {
        fprintf(stderr, "Erro: memoria insuficiente para alocar a fita.\n");
        return false;
    }
    memset(tape, BLANK, cap);
    if (len > 0) memcpy(tape, input, len);

    State current = Q0;
    size_t head = 0;
    size_t step = 0;
    size_t used_len = (len > 0) ? len : 1;

    /* Cada linha do traco mostra o estado e a fita DEPOIS da regra daquela
     * linha; a linha 0 e a configuracao inicial, sem regra aplicada. */
    if (verbose) {
        printf("\n=== Execucao para entrada: \"%s\" ===\n", input);
        printf("%-5s | %-4s | %-22s | %s\n", "Passo", "Est.", "Regra usada", "Fita");
        printf("------+------+------------------------+----------------\n");
        /* "—" ocupa 1 coluna na tela, entao completamos com 21 espacos */
        printf("%-5zu | %-4s | \xE2\x80\x94%21s | ", step, state_name(current), "");
        print_tape(tape, head, used_len);
        printf("\n");
    }

    while (1) {
        char sym = tape[head];
        Transition t = get_transition(current, sym);

        if (!t.defined) {
            if (verbose) {
                printf("Resultado: %s (total: %zu transicoes)\n",
                       (current == QA) ? "ACEITA" : "REJEITA", step);
            }
            free(tape);
            return (current == QA);
        }

        char rule_buf[32];
        if (verbose) {
            snprintf(rule_buf, sizeof(rule_buf), "%s, %c -> %s, %c, %c",
                     state_name(current), sym,
                     state_name(t.next_state), t.write_sym,
                     (t.move > 0) ? 'D' : 'E');
        }

        tape[head] = t.write_sym;
        current = t.next_state;
        if (t.move < 0 && head > 0) {
            head--;
        } else if (t.move > 0) {
            head++;
        }
        step++;

        /* Expande a fita antes de ler ou imprimir a nova posicao da cabeca */
        if (head >= cap) {
            size_t new_cap = cap * 2;
            char *tmp = (char*)realloc(tape, new_cap);
            if (!tmp) {
                fprintf(stderr, "Erro: memoria insuficiente ao expandir a fita.\n");
                free(tape);
                return false;
            }
            memset(tmp + cap, BLANK, new_cap - cap);
            tape = tmp;
            cap = new_cap;
        }
        if (head >= used_len) used_len = head + 1;

        if (verbose) {
            printf("%-5zu | %-4s | %-22s | ", step, state_name(current), rule_buf);
            print_tape(tape, head, used_len);
            printf("\n");
        }
    }
}

/* Oraculo matematico exato para L = { a^i b^j : j > i >= 0 } */
static bool expected_a3(const char *s) {
    size_t i = 0, j = 0, k = 0;
    while (s[k] == 'a') { i++; k++; }
    while (s[k] == 'b') { j++; k++; }
    return (s[k] == '\0') && (j > i);
}

static int run_exhaustive_tests(void) {
    run_turing_machine("abb", true);
    run_turing_machine("aab", true);

    int total = 0, passed = 0;
    char buf[16];
    for (int len = 0; len <= 8; len++) {
        int combos = 1 << len;
        for (int mask = 0; mask < combos; mask++) {
            for (int bit = 0; bit < len; bit++) {
                buf[bit] = ((mask >> bit) & 1) ? 'b' : 'a';
            }
            buf[len] = '\0';
            bool got = run_turing_machine(buf, false);
            bool exp = expected_a3(buf);
            total++;
            if (got == exp) {
                passed++;
            } else {
                printf("FALHA em \"%s\": obteve %d, esperado %d\n", buf, got, exp);
            }
        }
    }

    printf("\n=== Teste Exaustivo ({a,b}* ate tamanho 8) ===\n");
    printf("Total: %d/%d casos passaram.\n", passed, total);
    return (passed == total) ? 0 : 1;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        if (strcmp(argv[1], "--testes") == 0) {
            return run_exhaustive_tests();
        }
        for (int i = 1; i < argc; i++) {
            run_turing_machine(argv[i], true);
        }
        return 0;
    }

    printf("=== Maquina de Turing — Problema A3 (L = { a^i b^j : j > i >= 0 }) ===\n");
    printf("Digite qualquer cadeia com 'a' e 'b' (quantos quiser).\n");
    printf("Comandos: ENTER vazio testa cadeia vazia | 'testes' roda 511 casos | 'sair' encerra.\n");

    while (1) {
        printf("\nEntrada > ");
        fflush(stdout);
        char *line = read_dynamic_line();
        if (!line) break;

        if (strcmp(line, "sair") == 0) {
            free(line);
            break;
        }
        if (strcmp(line, "testes") == 0) {
            run_exhaustive_tests();
        } else {
            run_turing_machine(line, true);
        }
        free(line);
    }

    return 0;
}
