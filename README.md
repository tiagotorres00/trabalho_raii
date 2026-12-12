# RAII em C++ e gerenciamento determinístico de recursos em Java

Trabalho da disciplina Conceitos de Linguagens de Programação.

Integrante: Tiago Torres

O programa recebe uma lista de arquivos de texto pela linha de comando e mostra, para cada um, a quantidade de linhas, palavras e caracteres, além dos totais dos arquivos processados com sucesso. Foi implementado duas vezes, uma em C++ (usando RAII) e outra em Java (usando try-with-resources), para comparar como cada linguagem garante a liberação dos arquivos.

## Estrutura do repositório

```
trabalho_raii/
├── README.md
├── relatorio.pdf
├── cpp/
│   └── contador.cpp
├── java/
│   └── Contador.java
└── testes/
    ├── valido1.txt
    ├── valido2.txt
    ├── valido3.txt
    ├── com_erro.txt
    └── vazio.txt
```

## O que é preciso ter instalado

- Um compilador C++ (g++).
- O JDK do Java.

## Compilação

Todos os comandos são executados a partir da pasta raiz do repositório.

C++:

```
g++ -Wall -o contador cpp/contador.cpp
```

Java:

```
javac -d out java/Contador.java
```

## Execução

O programa recebe os nomes dos arquivos como argumentos.

C++ (Linux/Mac):

```
./contador testes/valido1.txt testes/valido2.txt
```

C++ (Windows, PowerShell):

```
.\contador.exe testes\valido1.txt testes\valido2.txt
```

Java:

```
java -cp out Contador testes/valido1.txt testes/valido2.txt
```


## Como rodar os testes (T1 a T6)

Os testes usam os arquivos da pasta `testes/`. Rode cada um nas duas versões e compare as saídas. Abaixo, os comandos para Linux/Mac (no Windows, troque `./contador` por `.\contador.exe` e `/` por `\`).

| Teste | Situação | Comando C++ | Comando Java |
|---|---|---|---|
| T1 | Um arquivo válido | `./contador testes/valido1.txt` | `java -cp out Contador testes/valido1.txt` |
| T2 | Vários arquivos válidos | `./contador testes/valido1.txt testes/valido2.txt testes/valido3.txt` | `java -cp out Contador testes/valido1.txt testes/valido2.txt testes/valido3.txt` |
| T3 | Arquivo inexistente | `./contador testes/nao_existe.txt` | `java -cp out Contador testes/nao_existe.txt` |
| T4 | Arquivo com `#ERRO#` | `./contador testes/com_erro.txt` | `java -cp out Contador testes/com_erro.txt` |
| T5 | Erro em arquivo do meio | `./contador testes/valido1.txt testes/com_erro.txt testes/valido3.txt` | `java -cp out Contador testes/valido1.txt testes/com_erro.txt testes/valido3.txt` |
| T6 | Arquivo vazio | `./contador testes/vazio.txt` | `java -cp out Contador testes/vazio.txt` |

Resultados esperados (iguais nas duas versões):

- T1: `valido1.txt | 3 | 6 | 35`
- T2: total `9 | 18 | 101`
- T3: `ERRO: nao foi possivel abrir o arquivo`
- T4: `ERRO: encontrada a sequencia #ERRO#, arquivo ignorado`
- T5: `valido1` e `valido3` processados, `com_erro` ignorado, total `5 | 11 | 63`
- T6: `vazio.txt | 0 | 0 | 0`

As linhas que começam com `[trace]` são impressas no stderr pelas classes `Rastro` (C++) e `LeitorRastro` (Java). Elas existem só para mostrar nos testes quando cada arquivo é aberto e quando o escopo termina (arquivo fechado).

## Critérios de contagem

Iguais nas duas linguagens:

- Linha: cada trecho lido por `getline` (C++) ou `readLine` (Java). A última linha conta mesmo sem `\n` no final.
- Palavra: sequência de caracteres separada por espaços em branco (espaço ou tab).
- Caracteres: tamanho de cada linha, sem contar o `\n`.
- Linha com `#ERRO#`: se a sequência aparecer em qualquer posição, o arquivo é interrompido e nada dele entra nos totais.

Observação: os arquivos de teste usam só ASCII. O C++ conta bytes e o Java conta caracteres, então com acentos (UTF-8) os números de caracteres podem ser diferentes entre as duas versões.

## Relatório

O relatório completo, com o estudo conceitual, as implementações, os testes e a análise comparativa, está em `relatorio.pdf`.
