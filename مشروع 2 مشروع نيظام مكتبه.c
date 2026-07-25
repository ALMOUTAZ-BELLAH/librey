#include <stdio.h>
#include <string.h>

#define MAX 30

char titulo[MAX][100];
char autor[MAX][100];
int ano[MAX];
int status[MAX]; // 0 = Disponivel | 1 = Emprestado

int totalLivros = 0;

void adicionarLivro();
void emprestarLivro();
void devolverLivro();
void listarLivros();
void buscarLivro();
void relatorio();

int main()
{
    int opcao;

    do
    {
        printf("\n===== SISTEMA DE BIBLIOTECA =====\n");
        printf("1 - Adicionar livro\n");
        printf("2 - Emprestar livro\n");
        printf("3 - Devolver livro\n");
        printf("4 - Listar livros\n");
        printf("5 - Buscar livro\n");
        printf("6 - Relatorio\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao)
        {
            case 1:
                adicionarLivro();
                break;

            case 2:
                emprestarLivro();
                break;

            case 3:
                devolverLivro();
                break;

            case 4:
                listarLivros();
                break;

            case 5:
                buscarLivro();
                break;

            case 6:
                relatorio();
                break;

            case 0:
                printf("Programa encerrado.\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    return 0;
}

void adicionarLivro()
{
    if(totalLivros >= MAX)
    {
        printf("Limite de livros atingido.\n");
        return;
    }

    printf("Titulo: ");
    fgets(titulo[totalLivros],100,stdin);
    titulo[totalLivros][strcspn(titulo[totalLivros],"\n")] = '\0';

    printf("Autor: ");
    fgets(autor[totalLivros],100,stdin);
    autor[totalLivros][strcspn(autor[totalLivros],"\n")] = '\0';

    printf("Ano: ");
    scanf("%d",&ano[totalLivros]);
    getchar();

    status[totalLivros] = 0;

    totalLivros++;

    printf("Livro adicionado com sucesso!\n");
}

void emprestarLivro()
{
    char busca[100];

    printf("Titulo do livro: ");
    fgets(busca,100,stdin);
    busca[strcspn(busca,"\n")] = '\0';

    int i;

    for(i=0;i<totalLivros;i++)
    {
        if(strcmp(busca,titulo[i])==0)
        {
            if(status[i]==0)
            {
                status[i]=1;
                printf("Livro emprestado.\n");
            }
            else
            {
                printf("Livro ja esta emprestado.\n");
            }
            return;
        }
    }

    printf("Livro nao encontrado.\n");
}

void devolverLivro()
{
    char busca[100];

    printf("Titulo do livro: ");
    fgets(busca,100,stdin);
    busca[strcspn(busca,"\n")] = '\0';

    int i;

    for(i=0;i<totalLivros;i++)
    {
        if(strcmp(busca,titulo[i])==0)
        {
            if(status[i]==1)
            {
                status[i]=0;
                printf("Livro devolvido.\n");
            }
            else
            {
                printf("Livro ja esta disponivel.\n");
            }
            return;
        }
    }

    printf("Livro nao encontrado.\n");
}

void listarLivros()
{
    int i;

    if(totalLivros==0)
    {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    for(i=0;i<totalLivros;i++)
    {
        printf("\nLivro %d\n",i+1);
        printf("Titulo: %s\n",titulo[i]);
        printf("Autor: %s\n",autor[i]);
        printf("Ano: %d\n",ano[i]);

        if(status[i]==0)
            printf("Status: Disponivel\n");
        else
            printf("Status: Emprestado\n");
    }
}

void buscarLivro()
{
    char busca[100];

    printf("Titulo: ");
    fgets(busca,100,stdin);
    busca[strcspn(busca,"\n")] = '\0';

    int i;

    for(i=0;i<totalLivros;i++)
    {
        if(strcmp(busca,titulo[i])==0)
        {
            printf("\nLivro encontrado!\n");
            printf("Titulo: %s\n",titulo[i]);
            printf("Autor: %s\n",autor[i]);
            printf("Ano: %d\n",ano[i]);

            if(status[i]==0)
                printf("Status: Disponivel\n");
            else
                printf("Status: Emprestado\n");

            return;
        }
    }

    printf("Livro nao encontrado.\n");
}

void relatorio()
{
    int i;
    int emprestados=0;
    int disponiveis=0;

    for(i=0;i<totalLivros;i++)
    {
        if(status[i]==1)
            emprestados++;
        else
            disponiveis++;
    }

    printf("\n===== RELATORIO =====\n");
    printf("Total de livros: %d\n",totalLivros);
    printf("Emprestados: %d\n",emprestados);
    printf("Disponiveis: %d\n",disponiveis);

    printf("\nLivros emprestados:\n");

    for(i=0;i<totalLivros;i++)
    {
        if(status[i]==1)
        {
            printf("- %s\n",titulo[i]);
        }
    }
}