# Máquina de Turing Determinística — Problema A3

Implementação em linguagem C e documentação formal de uma **Máquina de Turing determinística de fita única (infinita à direita)** que reconhece a linguagem do **Problema A3 (Mais `b` do que `a`)**:

$$L = \lbrace a^i b^j : j > i \ge 0 \rbrace$$

Atividade em equipe desenvolvida para a disciplina de Linguagens Formais e Autômatos.

---

## Equipe

- **Felipe Araújo**
- **Enzo Emanoel**
- **Enzo Capitani**
- **Henry Kanemoto**
- **Tiago Rabelo**
- **Danilo Assunção**

---

## Estrutura do Projeto

| Arquivo | Descrição |
| :--- | :--- |
| `mt_a3.c` | Simulador completo da Máquina de Turing em C (fita e entrada com alocação dinâmica, modo interativo e bateria de 511 testes). |
| `Ficha_Entrega_A3.pdf` | Ficha oficial de entrega contendo a tupla formal, tabela de regras, classificação na Hierarquia de Chomsky, traços obrigatórios, declaração de uso de IA e código-fonte. |
| `Ficha_Entrega_A3.html` | Código-fonte HTML da ficha oficial de entrega. |
| `Orientacoes_Apresentacao_A3.pdf` | Roteiro de apresentação para os 6 integrantes, explicação didática dos estados e banco de perguntas para arguição. |
| `Orientacoes_Apresentacao_A3.html` | Código-fonte HTML do roteiro de apresentação e orientações da equipe. |

---

## Definição Formal da Máquina

$$M = (Q, \Sigma, \Gamma, \delta, q_0, q_a)$$

- $Q = \lbrace q_0, q_1, q_2, q_3, q_4, q_a \rbrace$
  - `q0`: Estado inicial; procura o próximo `a` livre para casar com um `b` ou detecta o fim do bloco de `a`s.
  - `q1`: Após marcar um `a` como `X`, avança à direita em busca do primeiro `b` livre.
  - `q2`: Após marcar um `b` como `Y`, retorna à esquerda até o `X` mais recente.
  - `q4`: Todos os `a`s já foram casados; pula os `Y`s à direita para confirmar se sobrou ao menos um `b` (e rejeita qualquer `a` fora de ordem).
  - `q3`: Já encontrou ao menos um `b` excedente; valida se restam apenas `b`s até o símbolo branco (`_`).
  - `qa`: Estado de aceitação.
- $\Sigma = \lbrace a, b \rbrace$ (alfabeto de entrada).
- $\Gamma = \lbrace a, b, X, Y, \sqcup \rbrace$ (alfabeto da fita, onde $\sqcup$ — representado por `_` no código — é o branco).
- $q_0$: Estado inicial.
- $q_a$: Estado de aceitação.

### Tabela de Transição ($\delta$)

> Pares `(estado, símbolo)` sem regra definida fazem a máquina parar imediatamente (aceita se parar em `qa`; rejeita em qualquer outro estado).

| Estado | Símbolo lido | Próximo estado | Símbolo escrito | Direção |
| :---: | :---: | :---: | :---: | :---: |
| `q0` | `a` | `q1` | `X` | `D` |
| `q0` | `Y` | `q4` | `Y` | `D` |
| `q0` | `b` | `q3` | `b` | `D` |
| `q1` | `a` | `q1` | `a` | `D` |
| `q1` | `Y` | `q1` | `Y` | `D` |
| `q1` | `b` | `q2` | `Y` | `E` |
| `q2` | `a` | `q2` | `a` | `E` |
| `q2` | `Y` | `q2` | `Y` | `E` |
| `q2` | `X` | `q0` | `X` | `D` |
| `q4` | `Y` | `q4` | `Y` | `D` |
| `q4` | `b` | `q3` | `b` | `D` |
| `q3` | `b` | `q3` | `b` | `D` |
| `q3` | `_` | `qa` | `_` | `D` |

---

## Classificação na Hierarquia de Chomsky

A linguagem $L = \lbrace a^i b^j : j > i \ge 0 \rbrace$ é **Livre de Contexto (Tipo 2)** e **não é Regular**, como mostra o Lema do Bombeamento para linguagens regulares:

1. Suponha que $L$ seja regular, com constante de bombeamento $p$.
2. Tome $w = a^p b^{p+1}$. Como $w \in L$ e $|w| \ge p$, temos $w = xyz$ com $|xy| \le p$ e $|y| \ge 1$.
3. Como $|xy| \le p$, o $y$ só tem `a`s: $y = a^k$, com $k \ge 1$.
4. Bombeando para cima: $xy^2z = a^{p+k} b^{p+1}$. Como $p + k \ge p + 1$, a quantidade de `b` deixa de ser maior que a de `a`.
5. Logo $xy^2z \notin L$, o que é uma contradição. Portanto $L$ não é regular.

Uma máquina mais simples que bastaria para reconhecê-la é um **Autômato de Pilha Determinístico (APD)**.

---

## Como Compilar e Executar

### Requisitos
- Compilador C compatível com C11 (ex.: `gcc` ou `clang`).

### Compilação
```bash
gcc -Wall -Wextra -std=c11 -O2 mt_a3.c -o mt_a3
```

### Modos de Execução

1. **Modo interativo (entrada livre de qualquer tamanho):**
   ```bash
   ./mt_a3
   ```
   Digite qualquer cadeia formada por `a` e `b` (pressione `Enter` vazio para testar a cadeia vazia, `testes` para executar os 511 casos automáticos ou `sair` para encerrar).

2. **Passando entradas diretamente via linha de comando:**
   ```bash
   ./mt_a3 abb aab aabb ababb
   ```

3. **Executando os traços obrigatórios + bateria exaustiva (511 casos de tamanho 0 a 8):**
   ```bash
   ./mt_a3 --testes
   ```

---

## Exemplos de Execução

Cada linha mostra o estado e a fita **depois** de aplicar a regra daquela linha (a linha 0 é a configuração inicial).

### Entrada `abb` — ACEITA (6 transições)
```text
Passo | Est. | Regra usada            | Fita
------+------+------------------------+----------------
0     | q0   | —                      | [a]bb
1     | q1   | q0, a -> q1, X, D      | X[b]b
2     | q2   | q1, b -> q2, Y, E      | [X]Yb
3     | q0   | q2, X -> q0, X, D      | X[Y]b
4     | q4   | q0, Y -> q4, Y, D      | XY[b]
5     | q3   | q4, b -> q3, b, D      | XYb[_]
6     | qa   | q3, _ -> qa, _, D      | XYb_[_]
Resultado: ACEITA (total: 6 transicoes)
```

### Entrada `aab` — REJEITA (7 transições)
```text
Passo | Est. | Regra usada            | Fita
------+------+------------------------+----------------
0     | q0   | —                      | [a]ab
1     | q1   | q0, a -> q1, X, D      | X[a]b
2     | q1   | q1, a -> q1, a, D      | Xa[b]
3     | q2   | q1, b -> q2, Y, E      | X[a]Y
4     | q2   | q2, a -> q2, a, E      | [X]aY
5     | q0   | q2, X -> q0, X, D      | X[a]Y
6     | q1   | q0, a -> q1, X, D      | XX[Y]
7     | q1   | q1, Y -> q1, Y, D      | XXY[_]
Resultado: REJEITA (total: 7 transicoes)
```
