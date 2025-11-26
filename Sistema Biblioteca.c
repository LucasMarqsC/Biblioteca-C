#include <stdio.h>
#include <stdlib.h> // Fazer a alocação dinâmica dos vetores das structs.
#include <string.h>
#include <stdbool.h>
#include <time.h> // Para tratar sobre datas.
#include <ctype.h> // Será utilizado para validar algumas entradas de usuários.

struct livros
{
    int codigoLivro;
    char titulo[100];
    char autor[80];
    char editora[60];
    char anoDePublicacao[11];
    int numeroExemplaresDisp;
    bool status; // TRUE: Disponivel | FALSE: Nao disponivel.
};
struct usuarios
{
    int matricula;
    char nomeCompleto[100];
    char curso[50];
    char telefone[17];
    char dataCadastro[11];
};
struct emprestimos
{
    int codigoEmprestado;
    int matriculaUserE;
    int codigoLivroE;
    char dataEmprestimo[12];
    char dataDevolucao[12];
    bool status; // TRUE: Ativo | FALSE: Devolvido
};

struct livros *gBiblioteca = NULL; // Tamanho será dinâmico.
struct usuarios *gUsers = NULL; // Tamanho será dinâmico.
struct emprestimos *gEmprestimos = NULL; // Tamanho será dinâmico.

int gQuantidadeLivros = 0;
int gQuantidadeUsuarios = 0;
int gQuantidadeEmprestimos = 0;

// GUARDAM AS INFORMAÇÕES DOS TXTs EM VETORES DE STRUCTS

void leituraLivros() // Faz a vetor struct livros ler todos livros registrados.
{
    FILE *lerQuantidade = fopen("livros.txt", "r");
    char lerLinha[100]; // LIXO
    char numeroEtiqueta[10];
    while (fgets(numeroEtiqueta, 10, lerQuantidade) != NULL) // Le ate o ultimo codigo que é igual a quantidade
    {
        sscanf(numeroEtiqueta, "%d", &gQuantidadeLivros);
        int i;
        for (i = 0; i < 6; i++)
        {
            fgets(lerLinha, 100, lerQuantidade);
        }
    }
    fclose(lerQuantidade);

    if (gQuantidadeLivros > 0) 
    {
        size_t tamanhoNecessario = gQuantidadeLivros * sizeof(struct livros); // Vamos preparar a memória para X livros.
        
        struct livros *temp = (struct livros*) realloc(gBiblioteca, tamanhoNecessario); // Reajusta o tamanho do vetor global 'gBiblioteca'

        if (temp == NULL)
        {
            printf("ERRO CRITICO: Falha ao alocar memoria para os livros!\n");
            system("pause");
            free(gBiblioteca);
            exit(1); // Encerra o programa para não crashar depois
        }
        
        gBiblioteca = temp; // Atualiza o ponteiro global
    }

    FILE *lerLivros = fopen("livros.txt", "r");
    int iI;
    for (iI = 0; iI < gQuantidadeLivros; iI++) // Faz a leitura de todos os dados
    {
        fscanf(lerLivros ,"%i\n", &gBiblioteca[iI].codigoLivro);
        fgets(gBiblioteca[iI].titulo, 100, lerLivros);
        fgets(gBiblioteca[iI].autor, 80, lerLivros);
        fgets(gBiblioteca[iI].editora, 60, lerLivros);
        fgets(gBiblioteca[iI].anoDePublicacao, 15, lerLivros);
        fscanf(lerLivros ,"%i\n", &gBiblioteca[iI].numeroExemplaresDisp);
        if (gBiblioteca[iI].numeroExemplaresDisp >= 1) // Verifica se tem unidades disponiveis
        {
            gBiblioteca[iI].status = true; // Disponivel
        }
        else
        {
            gBiblioteca[iI].status = false; // Nao disponivel
        }
        fgets(lerLinha, 35, lerLivros);
    }
    fclose(lerLivros);
}

void leituraUsuarios() // Faz a vetor struct usuarios ler todos usuarios registrados.
{
    FILE *lerQuantidade = fopen("usuarios.txt", "r");
    char lerLinha[100]; // LIXO
    char numeroMatricula[10];
    while (fgets(numeroMatricula, 10, lerQuantidade) != NULL) // Le ate o ultimo codigo que é igual a quantidade
    {
        sscanf(numeroMatricula, "%d", &gQuantidadeUsuarios);
        int i;
        for (i = 0; i < 5; i++)
        {
            fgets(lerLinha, 100, lerQuantidade);
        }
    }
    fclose(lerQuantidade);

    if (gQuantidadeUsuarios > 0) 
    {
        size_t tamanhoNecessario = gQuantidadeUsuarios * sizeof(struct usuarios); // Vamos preparar a memória para X livros.
        
        struct usuarios *temp = (struct usuarios*) realloc(gUsers, tamanhoNecessario); // Reajusta o tamanho do vetor global 'gBiblioteca'

        if (temp == NULL) {
            printf("ERRO CRITICO: Falha ao alocar memoria para os usuarios!\n");
            system("pause");
            free(gBiblioteca);
            free(gUsers);
            exit(1); // Encerra o programa para não crashar depois
        }
        
        gUsers = temp; // Atualiza o ponteiro global
    }

    FILE *lerUsuarios = fopen("usuarios.txt", "r"); // Faz a leitura de todos os dados
    int iI;
    for (iI = 0; iI < gQuantidadeUsuarios; iI++)
    {
        fscanf(lerUsuarios ,"%i\n", &gUsers[iI].matricula);
        fgets(gUsers[iI].nomeCompleto, 100, lerUsuarios);
        fgets(gUsers[iI].curso, 80, lerUsuarios);
        fgets(gUsers[iI].telefone, 60, lerUsuarios);
        fgets(gUsers[iI].dataCadastro, 15, lerUsuarios);
        fgets(lerLinha, 35, lerUsuarios);
    }
    fclose(lerUsuarios);
}

void leituraEmprestimos() // Faz a vetor struct emprestimos ler todos emprestimos registrados.
{
    FILE *lerQuantidade = fopen("emprestimos.txt", "r");
    char lerLinha[100]; // LIXO
    char numeroEmprestimo[10];
    while (fgets(numeroEmprestimo, 10, lerQuantidade) != NULL) // Le ate o ultimo codigo que é igual a quantidade
    {
        sscanf(numeroEmprestimo, "%d", &gQuantidadeEmprestimos);
        int i;
        for (i = 0; i < 6; i++)
        {
            fgets(lerLinha, 100, lerQuantidade);
        }
    }
    fclose(lerQuantidade);

    if (gQuantidadeEmprestimos > 0) 
    {
        size_t tamanhoNecessario = gQuantidadeEmprestimos * sizeof(struct emprestimos); // Vamos preparar a memória para X livros.
        
        struct emprestimos *temp = (struct emprestimos*) realloc(gEmprestimos, tamanhoNecessario); // Reajusta o tamanho do vetor global 'gBiblioteca'

        if (temp == NULL) {
            printf("ERRO CRITICO: Falha ao alocar memoria para os emprestimos!\n");
            system("pause");
            free(gBiblioteca);
            free(gUsers);
            free(gEmprestimos);
            exit(1); // Encerra o programa para não crashar depois
        }
        
        gEmprestimos = temp; // Atualiza o ponteiro global
    }

    FILE *lerEmprestimos = fopen("emprestimos.txt", "r");
    int iI;
    for (iI = 0; iI < gQuantidadeEmprestimos; iI++) // Faz a leitura de todos os dados
    {
        fscanf(lerEmprestimos ,"%i\n", &gEmprestimos[iI].codigoEmprestado);
        fscanf(lerEmprestimos ,"%i\n", &gEmprestimos[iI].matriculaUserE);
        fscanf(lerEmprestimos ,"%i\n", &gEmprestimos[iI].codigoLivroE);
        fgets(gEmprestimos[iI].dataEmprestimo, 12, lerEmprestimos);
        fgets(gEmprestimos[iI].dataDevolucao, 12, lerEmprestimos);
        char lerStatus[12];
        fgets(lerStatus, 12, lerEmprestimos);
        if (strcmp(lerStatus, "Ativo\n") == 0)
        {
            gEmprestimos[iI].status = true;
        }
        else // Devolvido
        {
            gEmprestimos[iI].status = false;
        } 
        fgets(lerLinha, 35, lerEmprestimos);
    }
    fclose(lerEmprestimos);
}

// EXECUTA OS TXTs CASO O USUARIO AINDA NAO TENHA

void executarTxts() // Cria os arquivos caso o usuario ainda não tenha.
{
    FILE *txtLivros;
    txtLivros = fopen("livros.txt", "a");
    fclose(txtLivros);

    FILE *txtEmprestimos;
    txtEmprestimos = fopen("emprestimos.txt", "a");
    fclose(txtEmprestimos);

    FILE *txtUsuarios;
    txtUsuarios = fopen("usuarios.txt", "a");
    fclose(txtUsuarios);
}

// BACKUP SEMANAL DOS TXTs

void backupTxts() // Realiza o backup semanal dos Txts nos dias: 01, 08, 15 e 22.
{
    char diaAtual[4];
    time_t tempo = time(NULL); // Captura a data atual
    struct tm *infoTempo = localtime(&tempo);
    strftime(diaAtual, 4, "%d", infoTempo);

    if (strcmp(diaAtual, "01") == 0 || // Verirfica se a data é atual é dia 1, 8, 15 ouu 22.
    strcmp(diaAtual, "08") == 0 || 
    strcmp(diaAtual, "15") == 0 || 
    strcmp(diaAtual, "22") == 0)
    {
        FILE *bkpLTxt = fopen("livrosBKP.txt", "w"); // Cria/Reescreve o livrosBKP
        FILE *livrosTxt = fopen("livros.txt", "r"); // Le o txt original para escrever no livrosBKP

        int limitador = gQuantidadeLivros * 7; // Esse limitador calcula exatamente a quantidade de linhas que tem o livros.txt
        char leitorBkp[100];

		int i;
        for (i = 0; i < limitador; i++)
        {
            fgets(leitorBkp, 100, livrosTxt); // Le no original,
            fprintf(bkpLTxt, "%s", leitorBkp); // E escreve no backup.
        }
        fclose(bkpLTxt);
        fclose(livrosTxt);
        /*=============================================*/
        FILE *bkpUTxt = fopen("usuariosBKP.txt", "w"); // Cria/Reescreve o usuariosBKP
        FILE *usuariosTxt = fopen("usuarios.txt", "r"); // Le o txt original para escrever no usuariosBKP

        int limitador2 = gQuantidadeUsuarios * 6; // Esse limitador calcula exatamente a quantidade de linhas que tem o usuarios.txt
        char leitorBkp2[100];

		int j;
        for (j = 0; j < limitador2; j++)
        {
            fgets(leitorBkp2, 100, usuariosTxt); // Le no original,
            fprintf(bkpUTxt, "%s", leitorBkp2); // E escreve no backup.
        }
        fclose(bkpUTxt);
        fclose(usuariosTxt);
        /*=============================================*/
        FILE *bkpETxt = fopen("emprestimosBKP.txt", "w"); // Cria/Reescreve o emprestimosBKP
        FILE *emprestimosTxt = fopen("emprestimos.txt", "r"); // Le o txt original para escrever no emprestimosBKP

        int limitador3 = gQuantidadeEmprestimos * 7; // Esse limitador calcula exatamente a quantidade de linhas que tem o emprestimos.txt
        char leitorBkp3[100];

		int k;
        for (k = 0; k < limitador3; k++)
        {
            fgets(leitorBkp3, 100, emprestimosTxt); // Le no original,
            fprintf(bkpETxt, "%s", leitorBkp3); // E escreve no backup.
        }
        fclose(bkpETxt);
        fclose(emprestimosTxt);
    }
}

// VERIFICA ENTRADA DE NUMEROS

int verificarNumero() // Verifica se a entrada do usuário realmente é um número.
{
    bool verificarLaco; // Verificador do laço
    int valor; // Variavel a ser retornada
    int charsConsumidos = 0;
    do
    { // Entra nesse laço para verificar se o que esta sendo escrito pelo usuário é um número.
        valor = 0; // Recebe 0 por padrão pois 0 é um número inválido em qualquer situação do programa.
        verificarLaco = true;
        int verificacaoSucedida;
        char verificacaoNumero[100];

        fgets(verificacaoNumero, 100, stdin); // Lê a entrada do usuario
        size_t tamanho = strlen(verificacaoNumero); // Calcula o tamanho do número
        if (tamanho > 9) // Se o número for maior que 9, é invalido.
        {
            printf("Numero invalido, digite um numero valido por favor: ");
            verificarLaco = false;
            continue;
        }
        verificacaoSucedida = sscanf(verificacaoNumero, "%d%n", &valor, &charsConsumidos);
        bool falha = (valor <= 0) /*Proibe negativos ou 0*/ || (verificacaoNumero == 0) || (verificacaoSucedida == 0) || (verificacaoSucedida == 1 && !isspace(verificacaoNumero[charsConsumidos]));
        if (falha)
        {
            if (_stricmp(verificacaoNumero, "/cancelar\n") == 0 || _stricmp(verificacaoNumero, "/c\n") == 0)
            {
                return 0; // Caso o usuário digite /c irá dar falha na verificação, cairá a aqui e o programa irá verificar se ele digitou /c ou /cancelar, e retornará o valor 0 para validação nas funções.
            }
            printf("Numero invalido, digite um numero valido por favor: ");
            verificarLaco = false;
        }
    } while (verificarLaco == false);
    return valor;
}

// INICIALIZA OS COMPONENTES

void inicializarComponentes()
{
    executarTxts();
    leituraLivros();
    leituraUsuarios();
    leituraEmprestimos();
    backupTxts();
}

// FUNÇÃO DE CADA SUB MENU

void cadastroLivros() // Cadastra os Livros.
{
    int cadastroContagem = gQuantidadeLivros;
    struct livros cadastro;

    bool verificarCancelar(char* entradaC, int ocasiao); // ocasiao: 1
    void verificarCancelarInt(int ocasiaoInt); // ocasiaoInt: 1
    bool stringInvalida(const char *texto);
    bool aumentarVetorLivros();
    void removerEspacosInicio(char *str);
    bool verificarDatas(int dia, int mes, int ano);
    
    system("cls"); // Limpa o Console
    printf("---------------------------------------------------------------\n");
    printf("                       CADASTRO DE LIVRO\n");
    printf("---------------------------------------------------------------\n");
    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar o cadastro.\n");

    printf("Titulo: ");
    fgets(cadastro.titulo, 100, stdin);
    removerEspacosInicio(cadastro.titulo);
    while (stringInvalida(cadastro.titulo))
    {
        if (verificarCancelar(cadastro.titulo, 1) == true) return;
        printf("Insira um titulo valido: ");
        fgets(cadastro.titulo, 100, stdin);
        removerEspacosInicio(cadastro.titulo);
    }

    printf("Autor: ");
    fgets(cadastro.autor, 80, stdin);
    removerEspacosInicio(cadastro.autor);
    while (stringInvalida(cadastro.autor))
    {
        if (verificarCancelar(cadastro.autor, 1) == true) return;
        printf("Insira um autor valido: ");
        fgets(cadastro.autor, 80, stdin);
        removerEspacosInicio(cadastro.autor);
    }

    printf("Editora: ");
    fgets(cadastro.editora, 60, stdin);
    removerEspacosInicio(cadastro.editora);
    while (stringInvalida(cadastro.editora))
    {
        if (verificarCancelar(cadastro.editora, 1) == true) return;
        printf("Insira uma editora valido: ");
        fgets(cadastro.editora, 60, stdin);
        removerEspacosInicio(cadastro.editora);
    }

    printf("Numeros de Exemplares Disponiveis: ");
    cadastro.numeroExemplaresDisp = verificarNumero();
    if (cadastro.numeroExemplaresDisp == 0)
    { verificarCancelarInt(1); return;}

    do
    {
        printf("Data de Publicacao:\n");
        int dia, mes, ano;

        printf("Dia: ");
        dia = verificarNumero();
        if (dia == 0)
        { verificarCancelarInt(1); return;}

        printf("Mes: ");
        mes = verificarNumero();
        if (mes == 0)
        { verificarCancelarInt(1); return;}

        printf("Ano: ");
        ano = verificarNumero();
        if (ano == 0)
        { verificarCancelarInt(1); return;}
        if (verificarDatas(dia, mes, ano)) 
        {
            sprintf(cadastro.anoDePublicacao, "%02d/%02d/%d\n", dia, mes, ano);
            break;
        } 
        else 
        {
            printf("A data %02d/%02d/%d nao existe no calendario! Tente novamente.\n", dia, mes, ano);
        }
    } while (true);

    printf("Voce confirma o cadastro desse livro?\n");
    printf("1 - Sim\n");
    printf("2 - Nao\n");
    printf("Selecione a opcao: ");
    int confirmarCadastro;
    bool verificar;
    do
    {
        confirmarCadastro = verificarNumero();
        verificar = true;
        switch (confirmarCadastro)
        {
        case 1:

            if (aumentarVetorLivros() == false) // Realoca memoria para o vetor de structs
            {
                return; // Sai se não houver memória
            }
            gQuantidadeLivros++;

            gBiblioteca[cadastroContagem].codigoLivro = gQuantidadeLivros;
            strcpy(gBiblioteca[cadastroContagem].titulo, cadastro.titulo);
            strcpy(gBiblioteca[cadastroContagem].autor, cadastro.autor);
            strcpy(gBiblioteca[cadastroContagem].editora, cadastro.editora);
            strcpy(gBiblioteca[cadastroContagem].anoDePublicacao, cadastro.anoDePublicacao);
            gBiblioteca[cadastroContagem].numeroExemplaresDisp = cadastro.numeroExemplaresDisp;

            FILE *txtlivros;
            txtlivros = fopen("livros.txt", "a");

            fprintf(txtlivros, "%d\n", gBiblioteca[cadastroContagem].codigoLivro);
            fprintf(txtlivros, "%s", gBiblioteca[cadastroContagem].titulo);
            fprintf(txtlivros, "%s", gBiblioteca[cadastroContagem].autor);
            fprintf(txtlivros, "%s", gBiblioteca[cadastroContagem].editora);
            fprintf(txtlivros, "%s", gBiblioteca[cadastroContagem].anoDePublicacao);
            fprintf(txtlivros, "%d\n", gBiblioteca[cadastroContagem].numeroExemplaresDisp);
            fprintf(txtlivros, "----------------------------------\n");
            fclose(txtlivros);

            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf(" Livro cadastrado com sucesso! Codigo do livro cadastrado: #%d\n", gBiblioteca[cadastroContagem].codigoLivro);
            break;
        case 2:
            verificarCancelarInt(1);
            return;
            break;
        default:
            printf("Opcao invalida, insira uma opcao valida por favor: ");
            verificar = false;
            break;
        }
    } while (verificar == false);
    return;
}

void pesquisarLivros() // Pesquisa os Livros.
{
    char pesquisa[100];
    int filtro;
    bool validarFiltro2;

    if (gQuantidadeLivros < 1) // Se não existir livros
    {
        system("cls");
        printf("---------------------------------------------------------------\n");
        printf("                       PESQUISAR LIVRO\n");
        printf("---------------------------------------------------------------\n");
        printf("No momento ainda ha livros registrados para a pesquisa.\n");
        printf("1 - Cadastrar Livros\n");
        printf("2 - VOLTAR\n");
        printf("Selecione a opcao: ");
        int opcao;
        do
        {
            opcao = verificarNumero();
            switch (opcao)
            {
            case 1:
                cadastroLivros();
                return;
                break;
            case 2:
            system("cls");
                return;
                break;
            
            default:
                printf("Opcao invalida, insira uma valida por favor: ");
                break;
            }
        } while (opcao != 1 && opcao != 2);
    }

    bool verificarCancelar(char* entradaC, int ocasiao); // ocasiao = 2
    void verificarCancelarInt(int ocasiaoInt); // ocasiaoInt = 2
    void removerEspacosInicio(char *str);

    do
    {
        validarFiltro2 = true;
        system("cls");
        printf("---------------------------------------------------------------\n");
        printf("                       PESQUISAR LIVRO\n");
        printf("---------------------------------------------------------------\n");
        printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
        printf("Digite '/filtros' ou '/f' para aplicar um filtro de pesquisa.\n\n");
        printf("Pesquise um livro: ");
        fgets(pesquisa, 100, stdin);
        removerEspacosInicio(pesquisa);

        if (verificarCancelar(pesquisa, 2) == true) return;

        while (_stricmp(pesquisa, "/filtros\n") != 0 && _stricmp(pesquisa, "/f\n") != 0) // Verifica se o usuario digitou algo diferente de /filtros ou /f.
        {
            bool verificarExistenciaDeAlgo = false;
            do
            {
                if (_stricmp(pesquisa, "\n") != 0) // Verifica se a pesquisa foi algo diferente de apenas um enter
                {
                    size_t tamanhoPesquisa = strlen(pesquisa); // Calcula o tamanho da entrada do usuario
                    int codigoInt;
                    int verificarInt = sscanf(pesquisa, "%d", &codigoInt); // Tenta converter para uma variável int
                    tamanhoPesquisa = tamanhoPesquisa - 1; // Remove um pois ele também calcula o '\n', assim esse -1 é para ignorar ele
                    system("cls");
                    printf("Resultado(s):\n");
                    if (verificarInt == 1) // Se a entrada do usuario foi possivel converter para um numero, ele irá verificar se o codigo é igual a entrada
                    {
                        if (codigoInt > 0 && codigoInt <= gQuantidadeLivros) // Proibe codigo ser negativo e verifica se ele está no range da quantidade de livros
                        {
                            printf("----------------------------CODIGO-----------------------------\n");
                            printf("Codigo do Livro: #%i\n", gBiblioteca[codigoInt-1].codigoLivro);
                            printf("Titulo: %s", gBiblioteca[codigoInt-1].titulo);
                            printf("Autor: %s", gBiblioteca[codigoInt-1].autor);
                            printf("Editora: %s", gBiblioteca[codigoInt-1].editora);
                            printf("Ano de publicacao: %s", gBiblioteca[codigoInt-1].anoDePublicacao);
                            printf("Numero de exemplares disponiveis: %i\n", gBiblioteca[codigoInt-1].numeroExemplaresDisp);
                            verificarExistenciaDeAlgo = true;
                        }
                    }
                    int i;
                    for (i = 0; i < gQuantidadeLivros; i++)
                    {
                        if (_strnicmp(pesquisa, gBiblioteca[i].titulo, tamanhoPesquisa) == 0) // _strnicmp compara as strings até um certo limite de caracteres sem ser CaseSensitive.
                        {
                            printf("-----------------------------TITULO----------------------------\n");
                            printf("Codigo do Livro: #%i\n", gBiblioteca[i].codigoLivro);
                            printf("Titulo: %s", gBiblioteca[i].titulo);
                            printf("Autor: %s", gBiblioteca[i].autor);
                            printf("Editora: %s", gBiblioteca[i].editora);
                            printf("Ano de publicacao: %s", gBiblioteca[i].anoDePublicacao);
                            printf("Numero de exemplares disponiveis: %i\n", gBiblioteca[i].numeroExemplaresDisp);
                            verificarExistenciaDeAlgo = true;
                        }
                        if (_strnicmp(pesquisa, gBiblioteca[i].autor, tamanhoPesquisa) == 0)
                        {
                            printf("-----------------------------AUTOR-----------------------------\n");
                            printf("Codigo do Livro: #%i\n", gBiblioteca[i].codigoLivro);
                            printf("Titulo: %s", gBiblioteca[i].titulo);
                            printf("Autor: %s", gBiblioteca[i].autor);
                            printf("Editora: %s", gBiblioteca[i].editora);
                            printf("Ano de publicacao: %s", gBiblioteca[i].anoDePublicacao);
                            printf("Numero de exemplares disponiveis: %i\n", gBiblioteca[i].numeroExemplaresDisp);
                            verificarExistenciaDeAlgo = true;
                        }
                    }
                }
                if (verificarExistenciaDeAlgo == false)
                {
                    system("cls");
                    printf("---------------------------------------------------------------\n");
                    printf("                       PESQUISAR LIVRO\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
                    printf("Digite '/filtros' ou '/f' para aplicar um filtro de pesquisa.\n\n");
                    printf("Nao ha codigo de livros, titulos ou autores compativeis com a pesquisa, pesquise novamente: ");
                    fgets(pesquisa, 100, stdin);
                    removerEspacosInicio(pesquisa);

                    if (_stricmp(pesquisa, "/filtros\n") == 0 || _stricmp(pesquisa, "/f\n") == 0) break;
                    if (verificarCancelar(pesquisa, 2) == true) return;
                }
            } while (verificarExistenciaDeAlgo == false);
            if (_stricmp(pesquisa, "/filtros\n") == 0 || _stricmp(pesquisa, "/f\n") == 0) break;
            printf("---------------------------------------------------------------\n");
            printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
            printf("Digite '/filtros' ou '/f' para aplicar um filtro de pesquisa.\n\n");
            printf("Pesquisar novamente: ");
            fgets(pesquisa, 100, stdin);
            removerEspacosInicio(pesquisa);
            if (verificarCancelar(pesquisa, 2) == true) return;
        }

        int filtroCase;
        printf("---------------------------------------------------------------\n");
        printf("Voce deseja filtrar a pesquisa por quais desses: \n");
        printf("1 - Codigo\n");
        printf("2 - Titulo\n");
        printf("3 - Autor\n");
        printf("4 - CANCELAR FILTROS\n");
        printf("Selecione a opcao: ");
        bool verificarFiltro;
        do
        {
            verificarFiltro = true;
            filtroCase = verificarNumero();
            if (filtroCase == 0)
            { verificarCancelarInt(2); return; }
            switch (filtroCase)
            {
            case 1:
                filtro = 1;
                break;
            
            case 2:
                filtro = 2;
                break;

            case 3:
                filtro = 3;
                break;

            case 4:
                validarFiltro2 = false;
                break;
            
            default:
                printf("Opcao invalida, insira um numero correto por favor: ");
                verificarFiltro = false;
                break;
            }
        } while (verificarFiltro == false);
    } while (validarFiltro2 == false);
    
    if (filtro == 1)
    {
        int possivelCodigo;
        printf("Pesquise um livro pelo codigo especifico(No momento ha %i codigos de livros): ", gQuantidadeLivros);
        bool verificarQuantidadeCodigos;
        do
        {
            do
            {
                verificarQuantidadeCodigos = true;
                possivelCodigo = verificarNumero();

                if (possivelCodigo == 0)
                { verificarCancelarInt(2); return; }

                if (possivelCodigo > 0 && possivelCodigo <= gQuantidadeLivros)
                {
                    system("cls");
                    printf("Resultado:\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Codigo do Livro: #%i\n", gBiblioteca[possivelCodigo-1].codigoLivro);
                    printf("Titulo: %s", gBiblioteca[possivelCodigo-1].titulo);
                    printf("Autor: %s", gBiblioteca[possivelCodigo-1].autor);
                    printf("Editora: %s", gBiblioteca[possivelCodigo-1].editora);
                    printf("Autor: %s", gBiblioteca[possivelCodigo-1].anoDePublicacao);
                    printf("Numero de exemplares disponiveis: %i\n", gBiblioteca[possivelCodigo-1].numeroExemplaresDisp);
                    if (gBiblioteca[possivelCodigo-1].status == true)
                    {
                        printf("Status: Disponivel\n");
                    }
                    else
                    {
                        printf("Status: Indisponivel\n");
                    }
                    printf("---------------------------------------------------------------\n");
                }
                else
                {
                    printf("Nao ha livro com esse codigo, insira outro: ");
                    verificarQuantidadeCodigos = false;
                }
            } while (verificarQuantidadeCodigos == false);
        printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
        printf("Pesquisar outro codigo: ");
        } while (true); // LOOP
    }
    else if (filtro == 2)
    {
        char possivelTitulo[100];
        bool verificarExistenciaDeTitulos;
        printf("Pesquise um livro pelo titulo(Pressione somente 'Enter' para mostrar todos): ");
        do
        {
            verificarExistenciaDeTitulos = false;
            do
            {
                fgets(possivelTitulo, 100, stdin);
                removerEspacosInicio(possivelTitulo);

                if (verificarCancelar(possivelTitulo, 2) == true) return;

                size_t tamanhoPesquisa = strlen(possivelTitulo);
                tamanhoPesquisa = tamanhoPesquisa - 1;

                system("cls");
                printf("Resultado(s):\n");

                int i;
                for (i = 0; i < gQuantidadeLivros; i++)
                {
                    if (_strnicmp(possivelTitulo, gBiblioteca[i].titulo, tamanhoPesquisa) == 0)
                    {
                        printf("---------------------------------------------------------------\n");
                        printf("Codigo do Livro: #%i\n", gBiblioteca[i].codigoLivro);
                        printf("Titulo: %s", gBiblioteca[i].titulo);
                        printf("Autor: %s", gBiblioteca[i].autor);
                        printf("Editora: %s", gBiblioteca[i].editora);
                        printf("Ano de publicacao: %s", gBiblioteca[i].anoDePublicacao);
                        printf("Numero de exemplares disponiveis: %i\n", gBiblioteca[i].numeroExemplaresDisp);
                        if (gBiblioteca[i].status == true)
                        {
                            printf("Status: Disponivel\n");
                        }
                        else
                        {
                            printf("Status: Indisponivel\n");
                        }
                        printf("---------------------------------------------------------------\n");
                        verificarExistenciaDeTitulos = true;
                    }
                }
                if (verificarExistenciaDeTitulos == false)
                {
                    system("cls");
                    printf("---------------------------------------------------------------\n");
                    printf("                       PESQUISAR LIVRO\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
                    printf("Nao ha titulos compativeis com a pesquisa, pesquise outro.\n");
                    printf("Pesquise um livro pelo titulo(Pressione somente 'Enter' para mostrar todos): ");
                }
            } while (verificarExistenciaDeTitulos == false);
            printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
            printf("Pesquisar outro titulo: ");
        } while (true); // LOOP
    }
    else if (filtro == 3)
    {
        char possivelautor[100];
        bool verificarExistenciaDeAutores;
        printf("Pesquise um livro pelo autor(Pressione somente 'Enter' para mostrar todos): ");
        do
        {
            verificarExistenciaDeAutores = false;
            do
            {
                fgets(possivelautor, 100, stdin);
                removerEspacosInicio(possivelautor);
                
                if (verificarCancelar(possivelautor, 2) == true) return;

                size_t tamanhoPesquisa = strlen(possivelautor);
                tamanhoPesquisa = tamanhoPesquisa - 1;

                system("cls");
                printf("Resultado(s):\n");
                
                int i;
                for (i = 0; i < gQuantidadeLivros; i++)
                {
                    if (_strnicmp(possivelautor, gBiblioteca[i].autor, tamanhoPesquisa) == 0)
                    {
                        printf("---------------------------------------------------------------\n");
                        printf("Codigo do Livro: #%i\n", gBiblioteca[i].codigoLivro);
                        printf("Titulo: %s", gBiblioteca[i].titulo);
                        printf("Autor: %s", gBiblioteca[i].autor);
                        printf("Editora: %s", gBiblioteca[i].editora);
                        printf("Ano de publicacao: %s", gBiblioteca[i].anoDePublicacao);
                        printf("Numero de exemplares disponiveis: %i\n", gBiblioteca[i].numeroExemplaresDisp);
                        if (gBiblioteca[i].status == true)
                        {
                            printf("Status: Disponivel\n");
                        }
                        else
                        {
                            printf("Status: Indisponivel\n");
                        }
                        printf("---------------------------------------------------------------\n");
                        verificarExistenciaDeAutores = true;
                    }
                }
                if (verificarExistenciaDeAutores == false)
                {
                    system("cls");
                    printf("---------------------------------------------------------------\n");
                    printf("                       PESQUISAR LIVRO\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
                    printf("Nao ha autores compativeis com a pesquisa, pesquise outro.\n");
                    printf("Pesquise um livro pelo autor(Pressione somente 'Enter' para mostrar todos): ");
                }
            } while (verificarExistenciaDeAutores == false);
            printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
            printf("Pesquisar outro autor: ");
        } while (true);
    }
    return;
}

void livrosMaisEmprestados() // Ranking do Top 10 livros mais emprestados.
{
    typedef struct {
    int idLivro;
    int qtdEmprestimos;
    } RankingLivro;

    printf("---------------------------------------------------------------\n");
    printf("                RANKING: LIVROS MAIS EMPRESTADOS\n");
    printf("---------------------------------------------------------------\n");

    if (gQuantidadeLivros == 0 || gQuantidadeEmprestimos == 0) // Verifica se nao tem livros emprestados ou existentes.
    {
        printf("Nao ha dados suficientes para gerar um ranking.\n");
        printf("---------------------------------------------------------------\n");
        system("pause");
        return;
    }

    RankingLivro *rank = (RankingLivro*) malloc(gQuantidadeLivros * sizeof(RankingLivro)); // Criamos um vetor do tamanho exato da quantidade de livros existentes

    if (rank == NULL) {
        printf("Erro de memoria ao gerar ranking.\n");
        return;
    }

    int i;
    for (i = 0; i < gQuantidadeLivros; i++) // Prepara a lista com ID e zera os contadores
    {
        rank[i].idLivro = gBiblioteca[i].codigoLivro; // Guarda o ID real
        rank[i].qtdEmprestimos = 0;                   // Começa com 0
    }

    for (i = 0; i < gQuantidadeEmprestimos; i++)
    {
        int codigoDoLivroEmprestado = gEmprestimos[i].codigoLivroE;
        if (codigoDoLivroEmprestado > 0 && codigoDoLivroEmprestado <= gQuantidadeLivros) // Validação de segurança
        {
            rank[codigoDoLivroEmprestado - 1].qtdEmprestimos++;
        }
    }

    // Bubble Sort Decrescente: Maior -> Menor
    int j;
    for (i = 0; i < gQuantidadeLivros - 1; i++) {
        for (j = 0; j < gQuantidadeLivros - i - 1; j++) {
            if (rank[j].qtdEmprestimos < rank[j + 1].qtdEmprestimos) {
                // Troca de lugar (Swap)
                RankingLivro temp = rank[j];
                rank[j] = rank[j + 1];
                rank[j + 1] = temp;
            }
        }
    }

    int posicao = 1;
    int limite = (gQuantidadeLivros < 10) ? gQuantidadeLivros : 10; // O menor entre 10 e o total

    for (i = 0; i < limite; i++) {
        // Só mostra se teve pelo menos 1 empréstimo
        if (rank[i].qtdEmprestimos > 0)
        {
            int indiceBiblioteca = rank[i].idLivro - 1; 

            printf("#%02d - (%d) %s", 
                   posicao, 
                   rank[i].qtdEmprestimos, 
                   gBiblioteca[indiceBiblioteca].titulo);
            posicao++;
        }
    }

    if (posicao == 1) {
        printf("Nenhum livro foi emprestado ainda.\n");
    }

    free(rank); // Limpeza de Memória

    printf("---------------------------------------------------------------\n");
    system("pause");
    system("cls");
}

void cadastroUsuario() // Cadastra os Usuarios.
{
    int cadastroContagem = gQuantidadeUsuarios;
    struct usuarios cadastro;

    bool verificarCancelar(char* entradaC, int ocasiao); // ocasiao: 3
    void verificarCancelarInt(int ocasiaoInt); // ocasiaoInt = 3
    bool stringContemNumero(const char *str);
    bool stringContemLetra(const char *str);
    bool stringInvalida(const char *texto);
    bool aumentarVetorUsers();
    void removerEspacosInicio(char *str);
    
    system("cls"); // Limpa o Console
    printf("---------------------------------------------------------------\n");
    printf("                      CADASTRO DE USUARIO\n");
    printf("---------------------------------------------------------------\n");
    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar o cadastro.\n");

    printf("Nome Completo: ");
    fgets(cadastro.nomeCompleto, 100, stdin);
    removerEspacosInicio(cadastro.nomeCompleto);
    while (stringInvalida(cadastro.nomeCompleto) || stringContemNumero(cadastro.nomeCompleto))
    {
        if (verificarCancelar(cadastro.nomeCompleto, 3) == true) return;
        printf("Insira um nome valido: ");
        fgets(cadastro.nomeCompleto, 100, stdin);
        removerEspacosInicio(cadastro.nomeCompleto);
    }

    printf("Curso: ");
    fgets(cadastro.curso, 50, stdin);
    removerEspacosInicio(cadastro.curso);
    while (stringInvalida(cadastro.curso) || stringContemNumero(cadastro.curso))
    {   
        if (verificarCancelar(cadastro.curso, 3) == true) return;
        printf("Insira um curso valido: ");
        fgets(cadastro.curso, 50, stdin);
        removerEspacosInicio(cadastro.curso);
    }

    printf("Telefone: ");
    fgets(cadastro.telefone, 17, stdin);
    while (stringContemLetra(cadastro.telefone))
    {   
        if (verificarCancelar(cadastro.telefone, 3) == true) return;
        printf("Insira um telefone valido: ");
        fgets(cadastro.telefone, 17, stdin);
    }

    time_t tempo = time(NULL); // Captura a data atual
    struct tm *infoTempo = localtime(&tempo);
    strftime(cadastro.dataCadastro, 11, "%d/%m/%Y", infoTempo);
    strcat(cadastro.dataCadastro, "\n");

    printf("Voce confirma o cadastro desse usuario?\n");
    printf("1 - Sim\n");
    printf("2 - Nao\n");
    printf("Selecione a opcao: ");
    int confirmarCadastro;
    bool verificar;
    do
    {
        confirmarCadastro = verificarNumero();
        verificar = true;
        switch (confirmarCadastro)
        {
        case 1:
            if (aumentarVetorUsers() == false) // Realoca memoria para o vetor de structs
            {
                return; // Sai se não houver memória
            }
            gQuantidadeUsuarios++;

            gUsers[cadastroContagem].matricula = gQuantidadeUsuarios;
            strcpy(gUsers[cadastroContagem].nomeCompleto, cadastro.nomeCompleto);
            strcpy(gUsers[cadastroContagem].curso, cadastro.curso);
            strcpy(gUsers[cadastroContagem].dataCadastro, cadastro.dataCadastro);
            strcpy(gUsers[cadastroContagem].telefone, cadastro.telefone);

            FILE *txtusuarios;
            txtusuarios = fopen("usuarios.txt", "a");

            fprintf(txtusuarios, "%d\n", gUsers[cadastroContagem].matricula);
            fprintf(txtusuarios, "%s", gUsers[cadastroContagem].nomeCompleto);
            fprintf(txtusuarios, "%s", gUsers[cadastroContagem].curso);
            fprintf(txtusuarios, "%s", gUsers[cadastroContagem].telefone);
            fprintf(txtusuarios, "%s", gUsers[cadastroContagem].dataCadastro);
            fprintf(txtusuarios, "----------------------------------\n");
            fclose(txtusuarios);

            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf(" Usuario cadastrado com sucesso! Matricula do Usuario: #%d\n", gUsers[cadastroContagem].matricula);
            break;
        case 2:
            verificarCancelarInt(3);
            return;
            break;
        default:
            printf("Opcao invalida, insira uma opcao valida por favor: ");
            verificar = false;
            break;
        }
    } while (verificar == false);
    return;  
}

void pesquisarUsuario() // Pesquisa os Usuarios.
{
    char pesquisa[100];
    int filtro;
    bool validarFiltro2;

    if (gQuantidadeUsuarios < 1)
    {
        system("cls");
        printf("---------------------------------------------------------------\n");
        printf("                      PESQUISAR USUARIO\n");
        printf("---------------------------------------------------------------\n");
        printf("No momento ainda ha usuarios registrados para a pesquisa.\n");
        printf("1 - Cadastrar Usuarios\n");
        printf("2 - VOLTAR\n");
        printf("Selecione a opcao: ");
        int opcao;
        do
        {
            opcao = verificarNumero();
            switch (opcao)
            {
            case 1:
                cadastroUsuario();
                return;
                break;
            case 2:
            system("cls");
                return;
                break;
            
            default:
                printf("Opcao invalida, insira uma valida por favor: ");
                break;
            }
        } while (opcao != 1 && opcao != 2);
    }

    bool verificarCancelar(char* entradaC, int ocasiao); // ocasiao = 2
    void verificarCancelarInt(int ocasiaoInt); // ocasiaoInt = 2
    void removerEspacosInicio(char *str);
    
    do
    {
        validarFiltro2 = true;
        system("cls");
        printf("---------------------------------------------------------------\n");
        printf("                      PESQUISAR USUARIO\n");
        printf("---------------------------------------------------------------\n");
        printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
        printf("Digite '/filtros' ou '/f' para aplicar um filtro de pesquisa.\n\n");
        printf("Pesquise um usuario: ");
        fgets(pesquisa, 100, stdin);
        removerEspacosInicio(pesquisa);

        if (verificarCancelar(pesquisa, 2) == true) return;

        while (_stricmp(pesquisa, "/filtros\n") != 0 && _stricmp(pesquisa, "/f\n") != 0) // Verifica se o usuario NAO quer filtrar
        {
            bool verificarExistenciaDeAlgo = false;;
            do
            {
                if (strcmp(pesquisa, "\n") != 0)
                {
                    size_t tamanhoPesquisa = strlen(pesquisa);
                    int matriculaInt;
                    int verificarInt = sscanf(pesquisa, "%d", &matriculaInt);
                    tamanhoPesquisa = tamanhoPesquisa - 1;
                    system("cls");
                    printf("Resultado(s):\n");
                    if (verificarInt == 1)
                    {
                        if (matriculaInt > 0 && matriculaInt <= gQuantidadeUsuarios)
                        {
                            printf("---------------------------MATRICULA---------------------------\n");
                            printf("Matricula: #%i\n", gUsers[matriculaInt-1].matricula);
                            printf("Nome Completo: %s", gUsers[matriculaInt-1].nomeCompleto);
                            printf("Curso: %s", gUsers[matriculaInt-1].curso);
                            printf("Telefone: %s", gUsers[matriculaInt-1].telefone);
                            printf("Data de Cadastro: %s", gUsers[matriculaInt-1].dataCadastro);
                            verificarExistenciaDeAlgo = true;
                        }
                    }
                    int i;
                    for (i = 0; i < gQuantidadeUsuarios; i++)
                    {
                        if (_strnicmp(pesquisa, gUsers[i].nomeCompleto, tamanhoPesquisa) == 0)
                        {
                            printf("----------------------------NOME---------------------------\n");
                            printf("Matricula: #%i\n", gUsers[i].matricula);
                            printf("Nome Completo: %s", gUsers[i].nomeCompleto);
                            printf("Curso: %s", gUsers[i].curso);
                            printf("Telefone: %s", gUsers[i].telefone);
                            printf("Data de Cadastro: %s", gUsers[i].dataCadastro);
                            verificarExistenciaDeAlgo = true;
                        }
                    }
                }
                if (verificarExistenciaDeAlgo == false)
                {
                    system("cls");
                    printf("---------------------------------------------------------------\n");
                    printf("                      PESQUISAR USUARIO\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
                    printf("Digite '/filtros' ou '/f' para aplicar um filtro de pesquisa.\n\n");
                    printf("Nao ha nomes de usuarios ou matriculas compativeis com a pesquisa, pesquise novamente: ");
                    fgets(pesquisa, 100, stdin);
                    removerEspacosInicio(pesquisa);

                    if (_stricmp(pesquisa, "/filtros\n") == 0 || _stricmp(pesquisa, "/f\n") == 0)
                    { break; }
                    if (verificarCancelar(pesquisa, 2) == true) return;
                }
            } while (verificarExistenciaDeAlgo == false);
            if (_stricmp(pesquisa, "/filtros\n") == 0 || _stricmp(pesquisa, "/f\n") == 0)
            { break; }
            printf("---------------------------------------------------------------\n");
            printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
            printf("Digite '/filtros' ou '/f' para aplicar um filtro de pesquisa.\n\n");
            printf("Pesquisar novamente: ");
            fgets(pesquisa, 100, stdin);
            removerEspacosInicio(pesquisa);
            if (verificarCancelar(pesquisa, 2) == true) return;
        }

        int filtroCase;
        printf("---------------------------------------------------------------\n");
        printf("Voce deseja filtrar a pesquisa por quais desses: \n");
        printf("1 - Matricula\n");
        printf("2 - Nome\n");
        printf("3 - CANCELAR FILTROS\n");
        printf("Selecione a opcao: ");
        bool verificarFiltro;
        do
        {
            verificarFiltro = true;
            filtroCase = verificarNumero();
            if (filtroCase == 0)
            { verificarCancelarInt(2); return; }
            switch (filtroCase)
            {
            case 1:
                filtro = 1;
                break;
            
            case 2:
                filtro = 2;
                break;

            case 3:
                validarFiltro2 = false;
                break;
            
            default:
                printf("Opcao invalida, insira um numero correto por favor: ");
                verificarFiltro = false;
                break;
            }
        } while (verificarFiltro == false);
    } while (validarFiltro2 == false);

    if (filtro == 1)
    {
        int possivelMatricula;
        printf("Pesquise um usuario pela matricula especifica(No momento ha %i usuarios matriculados): ", gQuantidadeUsuarios);
        bool verificarQuantidadeCodigos;
        do
        {
            do
            {
                verificarQuantidadeCodigos = true;
                possivelMatricula = verificarNumero();

                if (possivelMatricula == 0) // Verifica se usuario digitou '/cancelar'
                { verificarCancelarInt(2); return; }

                if (possivelMatricula > 0 && possivelMatricula <= gQuantidadeUsuarios)
                {
                    system("cls");
                    printf("Resultado:\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Matricula: #%i\n", gUsers[possivelMatricula-1].matricula);
                    printf("Nome Completo: %s", gUsers[possivelMatricula-1].nomeCompleto);
                    printf("Curso: %s", gUsers[possivelMatricula-1].curso);
                    printf("Telefone: %s", gUsers[possivelMatricula-1].telefone);
                    printf("Data de Cadastro: %s", gUsers[possivelMatricula-1].dataCadastro);
                    printf("---------------------------------------------------------------\n");
                }
                else
                {
                    printf("Nao ha usuario com essa matricula, insira outra: ");
                    verificarQuantidadeCodigos = false;
                }
            } while (verificarQuantidadeCodigos == false);
        printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
        printf("Pesquisar outra matricula: ");
        } while (true); // LOOP
    }
    else if (filtro == 2)
    {
        char possivelNome[100];
        bool verificarExistenciaDeNomes;
        printf("Pesquise um usuario pelo nome(Pressione somente 'Enter' para mostrar todos): ");
        do
        {
            verificarExistenciaDeNomes = false;
            do
            {
                fgets(possivelNome, 100, stdin);
                removerEspacosInicio(possivelNome);

                if (verificarCancelar(possivelNome, 2) == true) return;

                size_t tamanhoPesquisa = strlen(possivelNome);
                tamanhoPesquisa = tamanhoPesquisa - 1;

                system("cls");
                printf("Resultado(s):\n");

                int i;
                for (i = 0; i < gQuantidadeUsuarios; i++)
                {
                    if (_strnicmp(possivelNome, gUsers[i].nomeCompleto, tamanhoPesquisa) == 0)
                    {
                        printf("---------------------------------------------------------------\n");
                        printf("Matricula: #%i\n", gUsers[i].matricula);
                        printf("Nome Completo: %s", gUsers[i].nomeCompleto);
                        printf("Curso: %s", gUsers[i].curso);
                        printf("Telefone: %s", gUsers[i].telefone);
                        printf("Data de Cadastro: %s", gUsers[i].dataCadastro);
                        printf("---------------------------------------------------------------\n");
                        verificarExistenciaDeNomes = true;
                    }
                }
                if (verificarExistenciaDeNomes == false)
                {
                    system("cls");
                    printf("---------------------------------------------------------------\n");
                    printf("                      PESQUISAR USUARIO\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a pesquisa.\n");
                    printf("Nao ha nomes compativeis com a pesquisa, pesquise outro.\n");
                    printf("Pesquise um usuario pelo nome(Pressione somente 'Enter' para mostrar todos): ");
                }
            } while (verificarExistenciaDeNomes == false);
            printf("Digite '/c' para sair da pesquisa a qualquer momento.\n");
            printf("Pesquisar outro nome: ");
        } while (true); // LOOP
    }
    return;
}

void emprestimosAtrasados() // Mostra TODOS emprestimos atrasados.
{
    time_t stringParaSegundos(char* dataString);

    char dataAtual[12];
    time_t tempo = time(NULL); // Captura a data atual
    struct tm *infoTempo = localtime(&tempo);
    strftime(dataAtual, 11, "%d/%m/%Y", infoTempo);

    system("cls");
    printf("---------------------------------------------------------------\n");
    printf("                     EMPRESTIMOS ATRASADOS\n");
    printf("---------------------------------------------------------------\n");

    bool nenhumAtrasado = true;
    int i;
    for (i = 0; i < gQuantidadeEmprestimos; i++)
    {
        if (gEmprestimos[i].status)
        {
            char dataDevolucaoEmprestimo[12];
            strcpy(dataDevolucaoEmprestimo, gEmprestimos[i].dataDevolucao); // Definido essa string para não alterar a original.
            dataDevolucaoEmprestimo[strcspn(dataDevolucaoEmprestimo, "\n")] = '\0'; // Remove o \n que vem por padrão.
            time_t t_atual = stringParaSegundos(dataDevolucaoEmprestimo);
            time_t t_devolucao = stringParaSegundos(dataAtual);
            double atrasadoOuNao = difftime(t_atual, t_devolucao);
            if (atrasadoOuNao < 0)
            {
                printf("Emprestimo #%i - Prevista para: %s",gEmprestimos[i].codigoEmprestado ,gEmprestimos[i].dataDevolucao);
                nenhumAtrasado = false;
            }
        }
    }
    if (nenhumAtrasado)
    {
        printf("No momento nao ha nenhum emprestimo atrasado.\n");
    }
    printf("---------------------------------------------------------------\n");
    system("pause");
    system("cls");
}

void realizarEmprestimo() // Realiza emprestimos.
{
    system("cls"); // Limpa o Console
    printf("---------------------------------------------------------------\n");
    printf("                      REALIZAR EMPRESTIMO\n");
    printf("---------------------------------------------------------------\n");
    if (gQuantidadeUsuarios < 1 && gQuantidadeLivros < 1)
    {
        printf("No momento nao ha usuarios e nem livros cadastrados para realizar emprestimos.\n");
        printf("1 - Cadastrar Usuarios\n");
        printf("2 - Cadastrar Livros\n");
        printf("3 - VOLTAR\n");
        printf("Selecione a opcao: ");
        int opcao;
        do
        {
            opcao = verificarNumero();
            switch (opcao)
            {
            case 1:
                cadastroUsuario();
                return;
                break;
            case 2:
                cadastroLivros();
                return;
                break;
            case 3:
            system("cls");
                return;
                break;
            
            default:
                printf("Opcao invalida, insira uma valida por favor: ");
                break;
            }
        } while (opcao != 1 && opcao != 2);
    }
    if (gQuantidadeUsuarios < 1)
    {
        printf("No momento nao ha usuarios cadastrados para realizar emprestimos.\n");
        printf("1 - Cadastrar Usuarios\n");
        printf("2 - VOLTAR\n");
        printf("Selecione a opcao: ");
        int opcao;
        do
        {
            opcao = verificarNumero();
            switch (opcao)
            {
            case 1:
                cadastroUsuario();
                return;
                break;
            case 2:
            system("cls");
                return;
                break;
            
            default:
                printf("Opcao invalida, insira uma valida por favor: ");
                break;
            }
        } while (opcao != 1 && opcao != 2);
    }
    if (gQuantidadeLivros < 1)
    {
        printf("No momento nao ha livros cadastrados para realizar emprestimos.\n");
        printf("1 - Cadastrar Livros\n");
        printf("2 - VOLTAR\n");
        printf("Selecione a opcao: ");
        int opcao;
        do
        {
            opcao = verificarNumero();
            switch (opcao)
            {
            case 1:
                cadastroLivros();
                return;
                break;
            case 2:
            system("cls");
                return;
                break;
            
            default:
                printf("Opcao invalida, insira uma valida por favor: ");
                break;
            }
        } while (opcao != 1 && opcao != 2);
    }

    int cadastroContagem = gQuantidadeEmprestimos;
    struct emprestimos cadastro;

    bool verificarCancelar(char* entradaC, int ocasiao); // ocasiao: 4
    void verificarCancelarInt(int ocasiaoInt); // ocasiaoInt: 4
    bool aumentarVetorEmprestimos();

    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar o cadastro.\n");

    int verificarUsuario;
    do
    {
        printf("Matricula do usuario: ");
        cadastro.matriculaUserE = verificarNumero();
        if (cadastro.matriculaUserE == 0)
        { verificarCancelarInt(4); return;}
        int i;
        for (i = 0; i < gQuantidadeUsuarios; i++)
        {
            if (gUsers[i].matricula == cadastro.matriculaUserE)
            {
                break;
            }
        }
        if (gUsers[i].matricula == cadastro.matriculaUserE)
        {
            printf("Usuario: %s", gUsers[i].nomeCompleto);
            printf("1 - Confirmar\n");
            printf("2 - Corrigir\n");
            printf("Selecione a opcao: ");
            int confirmarUsuario;
            do
            {
                confirmarUsuario = verificarNumero();
                if (confirmarUsuario == 0)
                { verificarCancelarInt(4); return;}
                switch (confirmarUsuario)
                {
                case 1:
                    verificarUsuario = 1;
                    break;

                case 2:
                    system("cls"); // Limpa o Console
                    printf("---------------------------------------------------------------\n");
                    printf("                      REALIZAR EMPRESTIMO\n");
                    printf("---------------------------------------------------------------\n");
                    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar o cadastro.\n");
                    verificarUsuario = 2;
                    break;
                
                default:
                    printf("Opcao invalida, insira uma opcao valida por favor: ");
                    verificarUsuario = 3;
                    break;
                }
            } while (verificarUsuario == 3);
        }
        else
        {
            printf("Essa matricula de usuario nao existe, insira outra por favor.\n");
            verificarUsuario = 2;
        }
    } while (verificarUsuario == 2);
    system("cls"); // Limpa o Console
    int verificarCodigo;
    do
    {
        printf("---------------------------------------------------------------\n");
        printf("                      REALIZAR EMPRESTIMO\n");
        printf("---------------------------------------------------------------\n");
        printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar o cadastro.\n");
        printf("Matricula do usuario: %i | %s", cadastro.matriculaUserE, gUsers[cadastro.matriculaUserE-1].nomeCompleto);
        printf("Codigo do livro: ");
        cadastro.codigoLivroE = verificarNumero();
        if (cadastro.codigoLivroE == 0)
        { verificarCancelarInt(4); return;}
        int i;
        for (i = 0; i < gQuantidadeLivros; i++)
        {
            if (gBiblioteca[i].codigoLivro == cadastro.codigoLivroE)
            {
                break;
            }
        }
        if (gBiblioteca[i].codigoLivro == cadastro.codigoLivroE)
        {
            if (gBiblioteca[i].numeroExemplaresDisp < 1)
            {
                system("cls"); // Limpa o Console
                printf("Nao ha numeros de exemplares desse livro disponiveis.\n");
                verificarCodigo = 2;
                continue;
            }
            printf("Titulo do livro: %s", gBiblioteca[i].titulo);
            printf("1 - Confirmar\n");
            printf("2 - Corrigir\n");
            printf("Selecione a opcao: ");
            int confirmarUsuario;
            do
            {
                confirmarUsuario = verificarNumero();
                if (confirmarUsuario == 0)
                { verificarCancelarInt(4); return;}
                switch (confirmarUsuario)
                {
                case 1:
                    verificarCodigo = 1;
                    break;

                case 2:
                    system("cls"); // Limpa o Console
                    verificarCodigo = 2;
                    break;
                
                default:
                    printf("Opcao invalida, insira uma opcao valida por favor: ");
                    verificarCodigo = 3;
                    break;
                }
            } while (verificarCodigo == 3);
        }
        else
        {
            system("cls"); // Limpa o Console
            printf("Esse codigo de livro nao existe, insira outro por favor.\n");
            verificarCodigo = 2;
        }
    } while (verificarCodigo == 2);

    time_t tempo = time(NULL); // Captura a data atual
    struct tm *infoTempo = localtime(&tempo);
    strftime(cadastro.dataEmprestimo, 11, "%d/%m/%Y", infoTempo);

    infoTempo->tm_mday += 7; // Calcula a devoluçao
    mktime(infoTempo);
    strftime(cadastro.dataDevolucao, 11, "%d/%m/%Y", infoTempo);

    strcat(cadastro.dataEmprestimo, "\n");
    strcat(cadastro.dataDevolucao, "\n");

    system("cls"); // Limpa o Console
    printf("---------------------------------------------------------------\n");
    printf("                      REALIZAR EMPRESTIMO\n");
    printf("---------------------------------------------------------------\n");
    printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar o cadastro.\n");
    printf("Matricula do usuario: %i | %s", cadastro.matriculaUserE, gUsers[cadastro.matriculaUserE-1].nomeCompleto);
    printf("Codigo do livro: %i | %s", cadastro.codigoLivroE, gBiblioteca[cadastro.codigoLivroE-1].titulo);
    printf("Data prevista para devolucao: %s", cadastro.dataDevolucao);
    printf("---------------------------------------------------------------\n");
    printf("Voce confirma esse emprestimo?\n");
    printf("1 - Sim\n");
    printf("2 - Nao\n");
    printf("Selecione a opcao: ");
    int confirmarCadastro;
    bool verificar;
    do
    {
        confirmarCadastro = verificarNumero();
        verificar = true;
        switch (confirmarCadastro)
        {
        case 1:
            if (aumentarVetorEmprestimos() == false) // Realoca memoria para o vetor de structs
            {
                return; // Sai se não houver memória
            }
            gQuantidadeEmprestimos++;

            gEmprestimos[cadastroContagem].codigoEmprestado = gQuantidadeEmprestimos;
            gEmprestimos[cadastroContagem].matriculaUserE = cadastro.matriculaUserE;
            gEmprestimos[cadastroContagem].codigoLivroE = cadastro.codigoLivroE;
            strcpy(gEmprestimos[cadastroContagem].dataEmprestimo, cadastro.dataEmprestimo);
            strcpy(gEmprestimos[cadastroContagem].dataDevolucao, cadastro.dataDevolucao);
            gEmprestimos[cadastroContagem].status = true;

            FILE *txtemprestimos;
            txtemprestimos = fopen("emprestimos.txt", "a");

            fprintf(txtemprestimos, "%d\n", gEmprestimos[cadastroContagem].codigoEmprestado);
            fprintf(txtemprestimos, "%d\n", gEmprestimos[cadastroContagem].matriculaUserE);
            fprintf(txtemprestimos, "%d\n", gEmprestimos[cadastroContagem].codigoLivroE);
            fprintf(txtemprestimos, "%s", gEmprestimos[cadastroContagem].dataEmprestimo);
            fprintf(txtemprestimos, "%s", gEmprestimos[cadastroContagem].dataDevolucao);
            fprintf(txtemprestimos, "Ativo\n"); // Status automático
            fprintf(txtemprestimos, "----------------------------------\n");
            fclose(txtemprestimos);

            gBiblioteca[cadastro.codigoLivroE-1].numeroExemplaresDisp--; // Diminui em 1 no numero de exemplares.

            FILE *txtL;
            txtL = fopen("livros.txt", "w");
            int iI;
            for (iI = 0; iI < gQuantidadeLivros; iI++)
            {
                fprintf(txtL, "%d\n", gBiblioteca[iI].codigoLivro);
                fprintf(txtL, "%s", gBiblioteca[iI].titulo);
                fprintf(txtL, "%s", gBiblioteca[iI].autor);
                fprintf(txtL, "%s", gBiblioteca[iI].editora);
                fprintf(txtL, "%s", gBiblioteca[iI].anoDePublicacao);
                fprintf(txtL, "%d\n", gBiblioteca[iI].numeroExemplaresDisp);
                fprintf(txtL, "----------------------------------\n");
            }
            fclose(txtL);

            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf("  Emprestimo realizado com sucesso! Codigo do emprestimo: #%d\n", gEmprestimos[cadastroContagem].codigoEmprestado);
            break;
        case 2:
            verificarCancelarInt(4);
            return;
            break;
        default:
            printf("Opcao invalida, insira uma opcao valida por favor: ");
            verificar = false;
            break;
        }
    } while (verificar == false);
    return;  
}

void emprestimosAtivos() // Lista todos emprestimos ativos no momento.
{
    printf("Lista de todos emprestimos ativos:\n");
    bool nenhumAtivo = true;
    int i;
    for (i = 0; i < gQuantidadeEmprestimos; i++)
    {
        if (gEmprestimos[i].status)
        {
            printf("---------------------------------------------------------------\n");
            printf("Emprestimo #%i\n", gEmprestimos[i].codigoEmprestado);
            printf("Codigo do emprestimo: %i\n", gEmprestimos[i].codigoEmprestado);
            printf("Matricula usuario: %i\n", gEmprestimos[i].matriculaUserE);
            printf("Codigo do livro: %i\n", gEmprestimos[i].codigoLivroE);
            printf("Data do emprestimo: %s", gEmprestimos[i].dataEmprestimo);
            printf("Data prevista de devolucao: %s", gEmprestimos[i].dataDevolucao);
            nenhumAtivo = false;
        }
    }
    if (nenhumAtivo)
    {
        printf("---------------------------------------------------------------\n");
        printf("No momento nao ha nenhum emprestimo ativo.\n");
    }
    printf("---------------------------------------------------------------\n");
    system("pause");
    system("cls");
}

void registrarDevolucao() // Registra devolução de empréstimos.
{
    bool nenhumAtivo = true;
    int i;
    for (i = 0; i < gQuantidadeEmprestimos; i++)
    {
        if (gEmprestimos[i].status)
        {
            nenhumAtivo = false;
        }
    }
    if (nenhumAtivo)
    {
        printf("---------------------------------------------------------------\n");
        printf("                       REALIZAR DEVOLUCAO\n");
        printf("---------------------------------------------------------------\n");
        printf("No momento nao ha nenhum emprestimo ativo para realizar a devolucao.\n");
        printf("---------------------------------------------------------------\n");
        system("pause");
        system("cls");
        return;
    }
    
    bool verificarCancelar(char* entradaC, int ocasiao); // ocasiao: 5
    void verificarCancelarInt(int ocasiaoInt); // ocasiaoInt: 5

    int numeroEmprestimo;
    bool verificarD;

    system("cls"); // Limpa o Console
    do
    {
        printf("---------------------------------------------------------------\n");
        printf("                       REALIZAR DEVOLUCAO\n");
        printf("---------------------------------------------------------------\n");
        printf("Digite a qualquer momento '/cancelar' ou '/c' para cancelar a devolucao.\n");
        printf("Digite o codigo do emprestimo para realizar a devolucao: ");
        numeroEmprestimo = verificarNumero();
        if (numeroEmprestimo == 0)
        { verificarCancelarInt(5); return;}
        bool verificarIfNoFor = false;
        int i;
        for (i = 0; i < gQuantidadeEmprestimos; i++)
        {
            if (numeroEmprestimo == gEmprestimos[i].codigoEmprestado && gEmprestimos[i].status == true)
            {
                verificarIfNoFor = true;
                printf("---------------------------------------------------------------\n");
                printf("Emprestimo:\n");
                printf("Codigo: %i\n", gEmprestimos[i].codigoEmprestado);
                printf("Matricula usuario: %i\n", gEmprestimos[i].matriculaUserE);
                printf("Codigo Livro: %i\n", gEmprestimos[i].codigoLivroE);
                printf("Data do emprestimo: %s", gEmprestimos[i].dataEmprestimo);
                printf("Data prevista de devolucao: %s", gEmprestimos[i].dataDevolucao);
                printf("---------------------------------------------------------------\n");
                printf("Voce deseja confirmar a devolucao?\n");
                printf("1 - Sim\n");
                printf("2 - Nao\n");
                printf("Selecione a opcao: ");
                int opcaoD = verificarNumero();
                if (opcaoD == 0)
                { verificarCancelarInt(5); return;}
                switch (opcaoD)
                {
                case 1:
                    gBiblioteca[gEmprestimos[i].codigoLivroE-1].numeroExemplaresDisp++; // Aumente em 1 no numero de exemplares do livro retornado do emprestimo.
                    FILE *txtLd = fopen("livros.txt", "w");
                    int iI;
                    for (iI = 0; iI < gQuantidadeLivros; iI++)
                    {
                        fprintf(txtLd, "%d\n", gBiblioteca[iI].codigoLivro);
                        fprintf(txtLd, "%s", gBiblioteca[iI].titulo);
                        fprintf(txtLd, "%s", gBiblioteca[iI].autor);
                        fprintf(txtLd, "%s", gBiblioteca[iI].editora);
                        fprintf(txtLd, "%s", gBiblioteca[iI].anoDePublicacao);
                        fprintf(txtLd, "%d\n", gBiblioteca[iI].numeroExemplaresDisp);
                        fprintf(txtLd, "----------------------------------\n");
                    }
                    fclose(txtLd);
                    FILE *txtEd = fopen("emprestimos.txt", "w");
                    gEmprestimos[gEmprestimos[i].codigoEmprestado-1].status = false; // Altera o status do emprestimo para devolvido.
                    int iI2;
                    for (iI2 = 0; iI2 < gQuantidadeEmprestimos; iI2++)
                    {
                        fprintf(txtEd, "%d\n", gEmprestimos[iI2].codigoEmprestado);
                        fprintf(txtEd, "%d\n", gEmprestimos[iI2].matriculaUserE);
                        fprintf(txtEd, "%d\n", gEmprestimos[iI2].codigoLivroE);
                        fprintf(txtEd, "%s", gEmprestimos[iI2].dataEmprestimo);
                        fprintf(txtEd, "%s", gEmprestimos[iI2].dataDevolucao);
                        if (gEmprestimos[iI2].status == true)
                        {
                            fprintf(txtEd, "Ativo\n");
                        }
                        else // false
                        {
                            fprintf(txtEd, "Devolvido\n");
                        }
                        fprintf(txtEd, "----------------------------------\n");
                    }
                    fclose(txtEd);

                    system("cls"); // Limpa o Console
                    printf("---------------------------------------------------------------\n");
                    printf("          Devolucao do livro registrada com sucesso!\n");
                    verificarD = false;
                    break;
                
                case 2:
                    verificarD = true;
                    system("cls"); // Limpa o Console
                    break;

                default:
                    system("cls"); // Limpa o Console
                    printf("Opcao invalida, insira uma opcao valida por favor.\n");
                    verificarD = true;
                    break;
                }
                break;
            }
            else if(numeroEmprestimo == gEmprestimos[i].codigoEmprestado && gEmprestimos[i].status == false)
            {
                system("cls"); // Limpa o Console
                printf("Codigo invalido, essa devolucao ja foi realizada.\n");
                verificarD = true;
                verificarIfNoFor = true;
                break;
            }
        }
        if (verificarIfNoFor == false)
        {
            system("cls"); // Limpa o Console
            printf("Codigo invalido, nao existe esse codigo de devolucao.\n");
            verificarD = true;
        }
    } while (verificarD == true);
}

// NAVEGAÇÃO DO USUARIO PELAS INTERFACES DE SUBMENUS

void submenus(const char *case1, const char *case2, const char *case3, const char *topico) // Responsável pelos SubMenus.
{
    system("cls"); // Limpa o Console
    printf("---------------------------------------------------------------\n");
    printf("                          %s\n", topico);
    printf("---------------------------------------------------------------\n");
    printf("%s", case1);
    printf("%s", case2);
    printf("%s", case3);
    printf("4 - VOLTAR\n");
    printf("Selecione a opcao: ");
    
    bool verificacao2;
    int numero;
    do
    {
        numero = verificarNumero();
        verificacao2 = false;
        switch (numero)
        {
        case 1:
            system("cls"); // Limpa o Console
            if (strcmp(topico, "LIVRO") == 0) // 1 - Cadastrar Livro
            {
                cadastroLivros();
            }
            else if (strcmp(topico, "USUARIOS") == 0) // 1 - Cadastrar Usuario
            {
                cadastroUsuario();
            }
            else if (strcmp(topico, "EMPRESTIMO") == 0) // 1 - Realizar Emprestimo
            {
                realizarEmprestimo();
            }
            break;

        case 2:
            system("cls"); // Limpa o Console
            if (strcmp(topico, "LIVRO") == 0) // 2 - Pesquisar Livro
            {
                pesquisarLivros();
            }
            else if (strcmp(topico, "USUARIOS") == 0) // 2 - Pesquisar Usuario
            {
                pesquisarUsuario();
            }
            else if (strcmp(topico, "EMPRESTIMO") == 0) // 2 - Emprestimos Ativos
            {
                emprestimosAtivos();
            }
            break;

        case 3:
            system("cls"); // Limpa o Console
            if (strcmp(topico, "LIVRO") == 0) // 3 - Mais emprestados
            {
                livrosMaisEmprestados();
            }
            else if (strcmp(topico, "USUARIOS") == 0) // 3 - Usuarios com Emprestimo em Atraso
            {
                emprestimosAtrasados();
            }
            else if (strcmp(topico, "EMPRESTIMO") == 0) // 3 - Registrar Devolução
            {
                registrarDevolucao();
            }
            break;

        case 4:
            system("cls"); // Limpa o Console
            break;

        default:
            printf("Opcao invalida, insira um numero correto por favor: ");
            verificacao2 = true;
            break;
        }
    } while (verificacao2);
}

// MAIN - MENUS

int main() // MAIN
{
    inicializarComponentes();
    do
    {
        printf("---------------------------------------------------------------\n");
        printf("                         BIBLIOTECA\n");
        printf("---------------------------------------------------------------\n");
        printf("1 - Livros\n");
        printf("2 - Usuarios\n");
        printf("3 - Emprestimo\n");
        printf("4 - Encerrar programa\n");
        printf("Selecione a opcao: ");

        int numeroMenu;
        bool verificacao;
        do
        {
            numeroMenu = verificarNumero();
            verificacao = false;
            switch (numeroMenu)
                {
                case 1: //LIVROS
                    submenus("1 - Cadastrar Livro\n", "2 - Pesquisar Livro\n", "3 - Livros Mais Emprestados\n", "LIVRO"); // 3 - Funcionalidade Avançada
                    break;

                case 2: //USUARIOS
                    submenus("1 - Cadastrar Usuario\n", "2 - Pesquisar Usuario\n", "3 - Usuarios com Emprestimo em Atraso\n", "USUARIOS"); // 3 - Funcionalide Avançada
                    break;
                    
                case 3: //EMPRESTIMO
                    submenus("1 - Realizar Emprestimo\n", "2 - Emprestimos Ativos\n", "3 - Registrar Devolucao\n", "EMPRESTIMO");
                    break;

                case 4: //ENCERRAR PROGRAMA
                    free(gBiblioteca);
                    free(gUsers);
                    free(gEmprestimos);
                    return 0;
                    break;

                default: //ERRO
                    printf("Opcao invalida, insira um numero correto por favor: ");
                    verificacao = true;
                    break;
                }
        } while (verificacao);
    } while (true);
}

// FUNCOES ESPECIFICAS

bool aumentarVetorLivros() // Aumenta o tamanho do vetor gBiblioteca
{
    int novoTamanho = gQuantidadeLivros + 1;
    size_t bytesNecessarios = novoTamanho * sizeof(struct livros); // Calcula novo tamanho do vetor

    struct livros *temp = (struct livros*) realloc(gBiblioteca, bytesNecessarios); // Realoca esse novo tamanho

    // Verificação de Segurança (Se a RAM do PC acabar)
    if (temp == NULL)
    {
        printf("ERRO CRITICO: Memoria insuficiente para cadastrar mais livros!\n");
        system("pause");
        return false;
    }

    gBiblioteca = temp; // Atualiza o ponteiro global
    
    return true;
}

bool aumentarVetorUsers() // Aumenta o tamanho do vetor gUsers
{
    int novoTamanho = gQuantidadeUsuarios + 1;
    size_t bytesNecessarios = novoTamanho * sizeof(struct usuarios); // Calcula novo tamanho do vetor

    struct usuarios *temp = (struct usuarios*) realloc(gUsers, bytesNecessarios); // Realoca esse novo tamanho

    // Verificação de Segurança (Se a RAM do PC acabar)
    if (temp == NULL)
    {
        printf("ERRO CRITICO: Memoria insuficiente para cadastrar mais usuarios!\n");
        system("pause");
        return false;
    }

    gUsers = temp; // Atualiza o ponteiro global
    
    return true;
}

bool aumentarVetorEmprestimos() // Aumenta o tamanho do vetor gEmprestimos
{
    int novoTamanho = gQuantidadeEmprestimos + 1;
    size_t bytesNecessarios = novoTamanho * sizeof(struct emprestimos); // Calcula novo tamanho do vetor

    struct emprestimos *temp = (struct emprestimos*) realloc(gEmprestimos, bytesNecessarios); // Realoca esse novo tamanho

    // Verificação de Segurança (Se a RAM do PC acabar)
    if (temp == NULL)
    {
        printf("ERRO CRITICO: Memoria insuficiente para cadastrar mais emprestimos!\n");
        system("pause");
        return false;
    }

    gEmprestimos = temp; // Atualiza o ponteiro global
    
    return true;
}

bool letraAcentoNumero(char c) // Verifica se a letra que o usuario digitou tem acento, se tiver permite.
{
    if (isalpha((unsigned char)c)) return true; // Verifica se é letra padrão (A-Z, a-z)

    const char *acentos = "áéíóúÁÉÍÓÚàèìòùÀÈÌÒÙâêîôûÂÊÎÔÛãõÃÕçÇñÑäëïöüÄËÏÖÜßÿýÝåÅøØ0123456789"; // Lista de caracteres acentuados permitidos

    if (strchr(acentos, c) != NULL) // Verifica se o caractere 'c' está dentro da lista 'acentos'
    {
        return true;
    }
    return false;
}

bool verificarCancelar(char *entradaC, const int ocasiao) // Verifica se o usuario digitou /c ou /cancelar.
{
    switch (ocasiao)
    {
    case 1: // CADASTRO LIVRO
        if (_stricmp(entradaC, "/cancelar\n") == 0 || _stricmp(entradaC, "/c\n") == 0)
        {
            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf("           Processo de cadastro de livro cancelado.\n");
            return true;
        }
        break;
    
    case 2: // PESQUISAS
        if (_stricmp(entradaC, "/cancelar\n") == 0 || _stricmp(entradaC, "/c\n") == 0)
        {
            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf("                     Pesquisa cancelada.\n");
            return true;
        }
        break;
    case 3: // CADASTRO USUARIO
        if (_stricmp(entradaC, "/cancelar\n") == 0 || _stricmp(entradaC, "/c\n") == 0)
        {
            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf("           Processo de cadastro de usuario cancelado.\n");
            return true;
        }
        break;
    case 4: // REALIZAR EMPRESTIMO
        if (_stricmp(entradaC, "/cancelar\n") == 0 || _stricmp(entradaC, "/c\n") == 0)
        {
            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf("        Processo de realizacao de emprestimo cancelada.\n");
            return true;
        }
        break;
    case 5: // REALIZAR DEVOLUÇÃO
        if (_stricmp(entradaC, "/cancelar\n") == 0 || _stricmp(entradaC, "/c\n") == 0)
        {
            system("cls"); // Limpa o Console
            printf("---------------------------------------------------------------\n");
            printf("         Processo de realizacao de devolucao cancelada.\n");
            return true;
        }
        break;
    default:
        break;
    }
    return false;
}

void verificarCancelarInt(const int ocasiaoInt) // Verifica se o usuario digitou /c ou /cancelar.
{
    switch (ocasiaoInt)
    {
    case 1: // CADASTRO LIVRO
        system("cls"); // Limpa o Console
        printf("---------------------------------------------------------------\n");
        printf("           Processo de cadastro de livro cancelado.\n");
        break;
    
    case 2: // PESQUISAS
        system("cls"); // Limpa o Console
        printf("---------------------------------------------------------------\n");
        printf("                     Pesquisa cancelada.\n");
        break;
    case 3: // CADASTRO USUARIO
        system("cls"); // Limpa o Console
        printf("---------------------------------------------------------------\n");
        printf("           Processo de cadastro de usuario cancelado.\n");
        break;
    case 4: // REALIZAR EMPRESTIMO
        system("cls"); // Limpa o Console
        printf("---------------------------------------------------------------\n");
        printf("        Processo de realizacao de emprestimo cancelada.\n");
        break;
    case 5: // REALIZAR DEVOLUÇÃO
        system("cls"); // Limpa o Console
        printf("---------------------------------------------------------------\n");
        printf("         Processo de realizacao de devolucao cancelada.\n");
        break;
    default:
        break;
    }
}

bool verificarDatas(int dia, int mes, int ano) // Verifica se a data do usuário é válida.
{
    bool anoBissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);

    if (ano < 1000 || ano > 2100) return false; 
    if (mes < 1 || mes > 12) return false;
    if (dia < 1) return false;

    int diasNoMes[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; // Definir dias de cada mês

    if (mes == 2 && anoBissexto) // Ajuste para Ano Bissexto (Fevereiro ganha 1 dia)
    {
        diasNoMes[2] = 29;
    }

    if (dia > diasNoMes[mes])
    {
        return false; // A data é inválida!
    }

    return true; // A data é válida!
}

int verificarDatasAntigo(const int diaMesAno) // Verifica se a data do usuário é válida.
{
    int dataRetornada;
    int anoAtual;
    dataRetornada = verificarNumero();
    if (dataRetornada == 0)
    { return 0; }

    switch (diaMesAno)
    {
    case 1: //DIA
        while (dataRetornada > 31 || dataRetornada <= 0)
        {
            printf("Dia invalido (deve ser 1-31). Insira um correto: ");
            dataRetornada = verificarNumero();
        }
        break;
    case 2: //MES
        while (dataRetornada > 12 || dataRetornada <= 0)
        {
            printf("Mes invalido (deve ser 1-12). Insira um correto: ");
            dataRetornada = verificarNumero();
        }
        break;
    case 3: //ANO
        anoAtual = 2025;
        while (dataRetornada > anoAtual || dataRetornada <= 0)
        {
            printf("Ano invalido, insira um correto: ");
            dataRetornada = verificarNumero();
        }
        break;
    default:
        printf("ERRO");
        break;
    }
    return dataRetornada;
}

bool stringInvalida(const char *texto) // Verifica se a string do usuario é vazia ou se ultrapassa o limite do vetor.
{
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] != '\n') // Verifica se o usuário ultrapassou o limite da string
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return true; 
    }
    int i;
    for (i = 0; texto[i] != '\0'; i++)
    {
        if (!letraAcentoNumero(texto[i]) && texto[i] != ' ' && texto[i] != '.' && texto[i] != '\n') // Verifica se tem algum símbolo proíbido.
        {
            return true; // Encontrou um símbolo proibido.
        }
    }
    bool naoHaLetrasNoCodigo = true;
    for (i = 0; texto[i] != '\0'; i++)
    {
        if (isalnum(texto[i])) // Verifica se tem pelo menos uma letra na string.
        {
            naoHaLetrasNoCodigo = false;
            break; // Achou uma letra e quebra o loop procurando mais.
        }
    }
    if (naoHaLetrasNoCodigo)
    {
        return true; // Verificou que não possui letras na string.
    }
    for (i = 0; texto[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)texto[i])) // Verifica se a string tem somente espaços vazios.
        {
            return false; // String válida.
        }
    }
    return true;
}

bool stringContemNumero(const char *texto) // Verifica se a entrada do usuario possui algum numero.
{
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] != '\n') // Verifica se o usuário ultrapassou o limite da string
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return true; 
    }
    int i;
    for (i = 0; texto[i] != '\0'; i++)
    {
        if (isdigit(texto[i]))
        {
            return true;
        }
    }
    return false;
}

bool stringContemLetra(const char *texto) // Verifica se a entrada do usuario possui alguma letra.
{
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] != '\n') // Verifica se o usuário ultrapassou o limite da string
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return true; 
    }
    int i;
    for (i = 0; texto[i] != '\0'; i++)
    {
        if (texto[i] == '\n')
        {
            continue;
        }
        if (!isdigit(texto[i])) // Se tiver letra, retorna true.
        {
            return true;
        }
    }
    return false;
}

time_t stringParaSegundos(char* dataString) // Transforma as datas em segundos para comparação
{
    struct tm t = {0};
    int dia, mes, ano;

    sscanf(dataString, "%d/%d/%d", &dia, &mes, &ano);

    t.tm_mday = dia;
    t.tm_mon  = mes - 1;
    t.tm_year = ano - 1900;
    t.tm_isdst = -1;

    return mktime(&t);
}

void removerEspacosInicio(char *str) // Remove os espaços que o usuario digitar antes de qualquer entrada valida.
{
    int inicio = 0;
    while (isspace((unsigned char)str[inicio])) // Encontra o índice do primeiro caractere que NÃO é espaço
    {
        inicio++;
    }

    if (inicio == 0) return; // Se inicio for 0, não tinha espaços. Retorna.

    int i = 0;
    while (str[inicio + i] != '\0') // Desloca todo o conteúdo para o começo (índice 0).
    {
        str[i] = str[inicio + i];
        i++;
    }

    str[i] = '\0'; // Finaliza a nova string com \0.
}
