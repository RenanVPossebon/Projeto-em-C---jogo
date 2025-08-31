#include<stdio.h>
#include<time.h>

typedef struct
{
    int forca;
    int vida;
    int defesa;
    int dinheiro;
    int pocao_cura;
} protagonista;

typedef struct
{
    int forca;
    int vida;
    int recompensa;
} slime;

typedef struct
{
    int forca;
    int vida;
    int recompensa;
} morcego;

typedef struct
{
    int forca;
    int vida;
    int recompensa;
} minotauro;

int encontro_aleatorio();
int loja(int dinheiro);
void caracteristicas_protagonista();
int caracteristicas_slime(int valor);
int caracteristicas_morcego(int valor);
int boss_minotauro(int valor);

int main()
{
    int rodada=1;
    int inimigo;
    int opcao;
    int opcao_compra;
    int erro;
    int ataque_inimigo;
    int vida_inimigo;
    int dinheiro_recebido_inimigo;
    int controla_fluxo=0;
    int controla_fluxo_acao[5]= {0,0,0,0,0};

    protagonista p;
    p.forca=3;
    p.vida=10;
    p.defesa=1;
    p.dinheiro=0;
    p.pocao_cura=3;

    do
    {
        controla_fluxo=0;
        if(rodada%6==0)
        {
            opcao_compra=loja(p.dinheiro);
            switch(opcao_compra)
            {
            case 0:
                controla_fluxo_acao[0]=1;
                break;
            case 1:
                controla_fluxo_acao[1]=1;
                break;
            case 2:
                controla_fluxo_acao[2]=2;
                break;
            case 3:
                controla_fluxo_acao[3]=3;
                break;
            case 4:
                controla_fluxo_acao[4]=4;
                break;
            }
        }
        else if(rodada%10==0)
        {
            printf("\nVoce encontrou um Minotauro");
            ataque_inimigo=boss_minotauro(1);
            vida_inimigo=boss_minotauro(2);
            dinheiro_recebido_inimigo=boss_minotauro(3);
        }
        else
        {
            inimigo=encontro_aleatorio();
            if(inimigo==0)
            {
                printf("\nVoce encontrou um slime");
                ataque_inimigo=caracteristicas_slime(1);
                vida_inimigo=caracteristicas_slime(2);
                dinheiro_recebido_inimigo=caracteristicas_slime(3);
            }
            if(inimigo==1)
            {
                printf("\nVoce encontrou um morcego");
                ataque_inimigo=caracteristicas_morcego(1);
                vida_inimigo=caracteristicas_morcego(2);
                dinheiro_recebido_inimigo=caracteristicas_morcego(3);
            }
        }
        while(controla_fluxo==0)
        {
            printf("\nO que voce deseja fazer: ");
            printf("\n[1] Atacar ");
            printf("\n[2] Usar pocao de cura, possui: %d",p.pocao_cura);
            if(controla_fluxo_acao[0]==1)
                printf("\n[3] Defender");
            if(controla_fluxo_acao[4]==1)
                printf("\n[4]Fugir");
                printf("\n");
            scanf("%d",&opcao);
//adicionar opcao de defesa e de fuga;
            switch(opcao)
            {
            case 1:
                erro=rand()%10;
                if(erro==0)
                    printf("\nvoce errou seu ataque");
                else
                    vida_inimigo-=p.forca;
                break;
            case 3:
                erro=rand()%10;
                if(controla_fluxo_acao[0]!=1)
                {
                    erro=11;
                    opcao=5;

                }

                if(erro<5)
                {
                    printf("defesa realizada com sucesso, hora de atacar");
                    vida_inimigo-=p.forca;
                }
                    if(erro>5 && erro <10)
                    {
                        printf("O inimigo rompeu sua defesa");
                        p.vida-=ataque_inimigo;
                    }
                    break;
                case 2:
                    p.vida+=15;
                    if(p.vida>10)
                        p.vida=10;
                    p.pocao_cura-=1;
                    break;
                case 4:
                erro=rand()%10;
                    if(controla_fluxo_acao[4]!=1)
                    {
                        erro=11;
                        opcao=5;
                    }
                    if(erro<=7){
                    printf("Voce fugiu");
                    }
                    if(erro>7 && erro>10)
                    printf("Impossivel fugir da batalha");

                default:
                    printf("\nopacao invalida,digite novamente");
                    break;
            }
                if(vida_inimigo>0)
                {
                    printf("\nele continua vivo, ataque novamente para derrota-lo");
                    printf("\nturno do inimigo : ");
                    printf("voce sofreu %d de dano",ataque_inimigo);
                    erro=rand()%10;
                    if(rodada%10==0)
                    {
                        if(erro<4)
                            printf("\ninimigo errou seu ataque");

                        else
                            p.vida=p.vida-ataque_inimigo;
                    }
                    if(rodada%10!=0)
                    {
                        if(erro<2)
                            printf("\ninimigo errou seu ataque");

                        else
                            p.vida=p.vida-ataque_inimigo;
                    }
                    printf("\nsua vida: %d \nvida do inimigo: %d",p.vida,vida_inimigo);
                    if(opcao==2)
                        ataque_inimigo+=1;
                }
                else
                {
                    printf("\nvoce o derrotou");
                    printf("\nvida restante: %d",p.vida);
                    p.dinheiro+=dinheiro_recebido_inimigo;
                    controla_fluxo=1;
                }
            }
            rodada++;
       } while(1);
        return 0;
    }

    int encontro_aleatorio()
    {
        int sorteio;
        srand(time(NULL));
        sorteio=rand()%2;
        return sorteio;
    }

    void caracteristicas_protagonista()
    {

    }

    int caracteristicas_slime(int valor)
    {
        slime s;
        s.forca=1;
        s.vida=4;
        s.recompensa=5;
        if(valor==1)
            return s.forca;
        if(valor==2)
            return s.vida;
        if(valor==3)
            return s.recompensa;
    }

    int caracteristicas_morcego(int valor)
    {
        morcego m;
        m.vida=3;
        m.forca=2;
        m.recompensa=4;
        if(valor==1)
            return m.forca;
        if(valor==2)
            return m.vida;
        if(valor==3)
            return m.recompensa;
    }

    int loja(int dinheiro)
    {
        printf("\n\n\nvoce achou um vendedor ambulante, ele tem algumas melhorias para oferecer");
        int compra;
        int opcao;
        int sorteio,sorteio1;
        int repetido[5], repetido1[5];
        int i;
        srand(time(NULL));
        for(i=0; i<2; i++)
        {
            repetido[i]=0;
        }
        for(i=0; i<2; i++)
        {
            repetido1[i]=0;
        }
        sorteio=rand()%5;
        if(sorteio==0)
        {
            if(repetido[0]==1)
                sorteio+=1;
            else
            {
                printf("\n[1]Escudo (tem 50%% de chance de te defender do dano inimigo e dar a oportunidade de atacar) VALOR-30");
                repetido[0]=1;
            }
        }
        if(sorteio==1)
        {
            if(repetido[1]==1)
                sorteio+=1;
            else
            {
                printf("\n[1]Espadas duplas(te deixa atacar duas vezes em uma unica rodada) VALOR-160");
                       repetido[1]=1;
                   }
                   }
                       if(sorteio==2)
                   {
                       if(repetido[2]==1)
                       sorteio+=1;
                       else
                   {
                       printf("\n[1]botas de velocidade(aumenta a chance de o inimigo errar o ataque) VALOR-35");
                repetido[2]=1;
            }
        }

        if(sorteio==3)
        {
            if(repetido[3]==1)
                sorteio+=1;
            else
            {
                printf("\n[1]Espadas flamejantes(deixa o inimigo pegando fogo - +1 de dano acumulado a cada rodadaVALOR-60");
                       repetido[3]=1;
                   }
                   }

                       if(sorteio==4)
                   {
                       if(repetido[4]==1)
                       sorteio-=1;
                       else
                   {
                       printf("\n[1]bomba de fumaca (te permite fugir da batalha com 80%% de chance - nao eh valido para chefes) VALOR-35");
                repetido[4]=1;
            }
        }

        sorteio1=rand()%5+5;
                 if(sorteio1==5)
        {
            if(repetido1[0]==1)
                sorteio1+=1;
            else
            {
                printf("\n[2]espada de madeira (+2 de dano)VALOR-20");
                       repetido1[0]=1;
                   }
                   }
                       if(sorteio1==6)
                   {
                       if(repetido1[1]==1)
                       sorteio1+=1;
                       else
                   {
                       printf("\n[[2]espada de pedra (+3 de dano)VALOR-40");
                       repetido1[1]=1;
                   }
               }

               if(sorteio1==7)
        {
            if(repetido1[2]==1)
                sorteio1+=1;
            else
            {
                printf("\n[2]espada de cobre (+4 de dano)VALOR-55");
                       repetido1[2]=1;
                   }
                   }

                       if(sorteio1==8)
                   {
                       if(repetido1[3]==1)
                       sorteio1+=1;
                       else
                   {
                       printf("\n[2]espada de ferro (+5 de dano)VALOR-75");
                repetido1[3]=1;
            }
        }

        if(sorteio1==9)
        {
            if(repetido1[4]==1)
                sorteio1+=1;
            else
            {
                printf("\n[2]espada de ouro (+6 de dano)VALOR-100");
                       repetido1[4]=1;
                   }
                   }

                       printf("\n[3]pocao de cura VALOR-15");
                       printf("\nvoce possui %d moedas",dinheiro);
                       printf("\n[1]comprar");
                       printf("\n[2]sair");
                       printf("\n");
                       scanf("%d",&opcao);
                       switch(opcao)
                   {
                       case 1:
       printf("\no que deseja comprar: ");
                       scanf("%d",&compra);
                       switch(compra)
                   {
                       case 1:
                       return sorteio;
                       break;
                       case 2:
                       return sorteio1;
                       break;
                       break;
                       case 3:return compra;break;
                   }
                       case 2:
                       return 1;
                       break;
                   }
                   }

                       int boss_minotauro(int valor)
                   {
                       minotauro mt;
                       mt.forca=4;
                       mt.vida=8;
                       mt.recompensa=30;
                       if(valor==1)
                       return mt.forca;
                       if(valor==2)
                       return mt.vida;
                       if(valor==3)
                       return mt.recompensa;
                   }
