import java.io.BufferedReader;
import java.io.IOException;
import java.io.FileReader;
import java.nio.file.Files;
import java.nio.file.NoSuchFileException;
import java.nio.file.Paths;

public class Contador {

    // Classe que implementa AutoCloseable, so pra mostrar quando o close() roda
    static class LeitorRastro implements AutoCloseable {
        private final BufferedReader leitor;
        private final String nome;

        LeitorRastro(String nome) throws IOException {
            this.nome = nome;
            System.err.println("[trace] abrindo " + nome);
            this.leitor = Files.newBufferedReader(Paths.get(nome));
        }

        String lerLinha() throws IOException {
            return leitor.readLine();
        }

        @Override
        public void close() throws IOException {
            leitor.close();
            System.err.println("[trace] fim do escopo de " + nome + " (arquivo fechado)");
        }
    }

    static final int OK = 0;
    static final int ERRO_ABERTURA = 1;
    static final int ERRO_MARCADOR = 2;
    static final int ERRO_LEITURA = 3;

    static long[] total = new long[3];   // linhas, palavras, caracteres

    static int processaArquivo(String nome, long[] resultado) {
        try (LeitorRastro arq = new LeitorRastro(nome)) {   // aquisicao do recurso
            long linhas = 0, palavras = 0, caracteres = 0;
            String linha;
            while ((linha = arq.lerLinha()) != null) {
                if (linha.contains("#ERRO#")) {
                    return ERRO_MARCADOR;      // retorno antecipado, close() e chamado automaticamente
                }
                linhas++;
                caracteres += linha.length();  // conta chars (sem o \n)

                String t = linha.trim();
                if (!t.isEmpty()) {
                    palavras += t.split("\\s+").length;
                }
            }
            resultado[0] = linhas;
            resultado[1] = palavras;
            resultado[2] = caracteres;
            return OK;
        } catch (NoSuchFileException e) {
            return ERRO_ABERTURA;
        } catch (IOException e) {
            return ERRO_LEITURA;
        }
    }

    public static void main(String[] args) {
        if (args.length < 1) {
            System.out.println("Uso: java Contador arquivo1 [arquivo2 ...]");
            return;
        }

        int ok = 0, falhas = 0;
        System.out.println("Arquivo | Linhas | Palavras | Caracteres");
        for (String nome : args) {
            long[] c = new long[3];
            int status = processaArquivo(nome, c);

            if (status == OK) {
                System.out.println(nome + " | " + c[0] + " | " + c[1] + " | " + c[2]);
                for (int i = 0; i < 3; i++) total[i] += c[i];
                ok++;
            } else if (status == ERRO_ABERTURA) {
                System.out.println(nome + " -> ERRO: nao foi possivel abrir o arquivo");
                falhas++;
            } else if (status == ERRO_MARCADOR) {
                System.out.println(nome + " -> ERRO: encontrada a sequencia #ERRO#, arquivo ignorado");
                falhas++;
            } else {
                System.out.println(nome + " -> ERRO: falha na leitura");
                falhas++;
            }
        }

        System.out.println("----");
        System.out.println("Processados com sucesso: " + ok + " | Com erro: " + falhas);
        System.out.println("TOTAL | " + total[0] + " | " + total[1] + " | " + total[2]);
    }
}
