#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <cctype>
#include <climits>
#include <iomanip>

using namespace std;

#define TAM 20
#define VAZIO ". "
#define PAREDE "🧱"

#define HEROI "😃"
#define POWERUP "😤"
#define PILULA "💊"
#define FANTASMA "👻"
#define TOTAL_FANTASMAS 10

#define CIMA 'w'
#define BAIXO 's'
#define ESQUERDA 'a'
#define DIREITA 'd'
#define BOMBA 'b'

#define MAX_RANKING 1000

template<typename T>
struct Personagem
{
    T icone;
    int lin = -1, col= -1;
    bool vivo = false;
    bool bomba = false;
};

template<typename T>
struct Item
{
    T icone = PILULA;
    int quantidade = -1;
    int lin= -1, col= -1;
    bool ativo = false;
};

struct Ranking
{
    string nome = "";
    int pontuacao = -1, tempo = -1;
    string dificuldade = "" ;
};

template<typename T>
void CriarMapa(T mat[TAM][TAM])
{
    int lin, col;

    for(lin = 0; lin<TAM; lin++){
        for(col = 0; col<TAM ;col++){
            if (col == 0 || lin == 0 || col == TAM-1 || lin == TAM-1 ){
                mat[lin][col] = PAREDE;
            }else{
                mat[lin][col] = VAZIO;
            }
        }
    }

    int centro;
    if (TAM % 2 == 0) {

        centro = (TAM / 2) - 1;
        mat[centro][centro] = PAREDE;

    }else{

        centro = TAM / 2;
        mat[centro][centro] = PAREDE;
    }

    int qtdParedes = TAM / 4;

    for (int i = 1; i < qtdParedes; i++)
    {
        mat[centro-i][centro] = PAREDE;
        mat[centro+i][centro] = PAREDE;
        mat[centro][centro-i] = PAREDE;
        mat[centro][centro+i] = PAREDE;
    }

}

template<typename T>
void PosicionarPersonagens(T mat[TAM][TAM], Personagem<T> fantasmas[], int numFanstamas, Personagem<T> &heroi)
{
    int lin, col, i;
    bool posicaoValida = false;

    srand(time(NULL));


    while(!posicaoValida){
        lin = rand() % TAM;
        col = rand() % TAM;

        if(mat[lin][col] == VAZIO){
            heroi.lin = lin;
            heroi.col = col;
            heroi.vivo = true;
            heroi.icone = HEROI;
            mat[lin][col] = HEROI;
            posicaoValida = true;
        }
    }


    for(i = 0; i < numFanstamas; i++){
        posicaoValida = false;
        while(!posicaoValida){
            lin = rand() % TAM;
            col = rand() % TAM;

            if(mat[lin][col] == VAZIO){
                fantasmas[i].lin = lin;
                fantasmas[i].col = col;
                fantasmas[i].vivo = true;
                fantasmas[i].icone = FANTASMA;
                mat[lin][col] = FANTASMA;
                posicaoValida = true;
            }
        }
    }
}

template<typename T>
void PosicionarItem(T mat[TAM][TAM], Item<T> &pilula)
{
    int lin, col;
    bool posicaoValida = false;

    if (pilula.quantidade == 0)
    {
        pilula.ativo = false;
        return;
    }

    while(!posicaoValida){
        lin = rand() % TAM;
        col = rand() % TAM;

        if(mat[lin][col] == VAZIO){
            pilula.lin = lin;
            pilula.col = col;
            pilula.ativo = true;
            mat[lin][col] = pilula.icone;
            posicaoValida = true;
        }
    }
}

template<typename T>
void ResetarObjetos(T mat[TAM][TAM], Personagem<T> &heroi, Personagem<T> fantasmas[], int numFantasmas, Item<T> &pilula)
{
    int lin, col;

    if (heroi.vivo == true)
    {
        lin = heroi.lin;
        col = heroi.col;
        mat[lin][col] = VAZIO;
        heroi.lin = -1;
        heroi.col = -1;
        heroi.vivo = false;
        heroi.bomba = false;
    }

    for(int i = 0; i < numFantasmas; i++){
        if (fantasmas[i].vivo == true)
        {
            lin = fantasmas[i].lin;
            col = fantasmas[i].col;
            mat[lin][col] = VAZIO;
            fantasmas[i].lin = -1;
            fantasmas[i].col = -1;
            fantasmas[i].vivo = false;
        }
    }

    if (pilula.ativo == true)
    {
        lin = pilula.lin;
        col = pilula.col;
        mat[lin][col] = VAZIO;
        pilula.lin = -1;
        pilula.col = -1;
        pilula.ativo = false;
        pilula.quantidade = -1;
    }
}

template<typename T>
bool ValidarMovimento(int lin, int col, T mat[TAM][TAM])
{
    if(lin < 0 || lin >= TAM || col < 0 || col >= TAM){
        return false;
    }

    if(mat[lin][col] == PAREDE){
        return false;
    }

    return true;
}

template<typename T>
void VerificarColisao(Personagem<T> &heroi, Personagem<T> fantasmas[], int numFantasmas, Item<T> &pilula, T mat[TAM][TAM])
{

    for(int i = 0; i < numFantasmas; i++)
    {
        if(fantasmas[i].vivo == true)
        {
            if(heroi.lin == fantasmas[i].lin && heroi.col == fantasmas[i].col)
            {
                heroi.vivo = false;
                return;
            }

            if(pilula.ativo == true && fantasmas[i].lin == pilula.lin && fantasmas[i].col == pilula.col)
            {
                PosicionarItem(mat, pilula);
            }
        }

    }


    if(pilula.ativo == true && heroi.lin == pilula.lin && heroi.col == pilula.col)
    {
        heroi.bomba = true;
        heroi.icone = POWERUP;
        mat[heroi.lin][heroi.col] = heroi.icone;
        pilula.ativo = false;
    }
}

template<typename T>
int AcionarBomba(Personagem<T> &heroi, Item<T> &pilula, Personagem<T> fantasmas[], int numFantasmas, T mat[TAM][TAM], int raio = 3)
{
    int lin = heroi.lin;
    int col = heroi.col;
    int kill = 0;

    if (heroi.bomba == true)
    {
        for(int i = lin; i >= lin - raio; i--)
        {
            if(mat[i][col] == FANTASMA)
            {
                for(int j = 0; j < numFantasmas; j++)
                {
                    if(fantasmas[j].lin == i && fantasmas[j].col == col)
                    {
                        fantasmas[j].vivo = false;
                        mat[i][col] = VAZIO;
                        kill++;

                    }
                }
            }else if(mat[i][col] == PAREDE) break;
        }

        for(int i = col; i <= col + raio; i++)
        {
            if(mat[lin][i] == FANTASMA)
            {
                for(int j = 0; j < numFantasmas; j++)
                {
                    if(fantasmas[j].lin == lin && fantasmas[j].col == i)
                    {
                        fantasmas[j].vivo = false;
                        mat[lin][i] = VAZIO;
                        kill++;
                    }
                }
            }else if(mat[lin][i] == PAREDE) break;
        }

        for(int i = lin; i <= lin + raio; i++)
        {
            if(mat[i][col] == FANTASMA)
            {
                for(int j = 0; j < numFantasmas; j++)
                {
                    if(fantasmas[j].lin == i && fantasmas[j].col == col)
                    {
                        fantasmas[j].vivo = false;
                        mat[i][col] = VAZIO;
                        kill++;
                    }
                }
            }else if(mat[i][col] == PAREDE) break;
        }

        for(int i = col; i >= col - raio; i--)
        {
            if(mat[lin][i] == FANTASMA)
            {
                for(int j = 0; j < numFantasmas; j++)
                {
                    if(fantasmas[j].lin == lin && fantasmas[j].col == i)
                    {
                        fantasmas[j].vivo = false;
                        mat[lin][i] = VAZIO;
                        kill++;
                    }
                }
            }else if(mat[lin][i] == PAREDE) break;
        }

        pilula.quantidade--;
        pilula.ativo = true;
        heroi.bomba = false;
        heroi.icone = HEROI;
        mat[heroi.lin][heroi.col] = heroi.icone;
        PosicionarItem(mat, pilula);

    }

    return kill;
}

template<typename T>
void Movimentar(char direcao, Personagem<T> &heroi, T mat[TAM][TAM])
{
    int lin = heroi.lin;
    int col = heroi.col;

    switch(direcao){
        case CIMA: {
            lin--;
            break;
        }
        case BAIXO: {
            lin++;
            break;
        }
        case ESQUERDA: {
            col--;
            break;
        }
        case DIREITA: {
            col++;
            break;
        }
    }

    if(ValidarMovimento(lin, col, mat)){
        mat[heroi.lin][heroi.col] = VAZIO;
        heroi.lin = lin;
        heroi.col = col;
        mat[heroi.lin][heroi.col] = heroi.icone;
    }
}

template<typename T>
void Movimentar(Personagem<T> fantasma[], int numFantasma, T mat[TAM][TAM])
{
    for (int i = 0; i < numFantasma; i++)
    {
        if(fantasma[i].vivo == false) continue;

        int lin = fantasma[i].lin;
        int col = fantasma[i].col;

        do{

            lin = fantasma[i].lin;
            col = fantasma[i].col;

            int movimento = rand() % 4;

            switch(movimento){
                case 0: {
                    lin--;
                    break;
                }
                case 1: {
                    lin++;
                    break;
                }
                case 2: {
                    col--;
                    break;
                }
                case 3: {
                    col++;
                    break;
                }
            }

        }while(!ValidarMovimento(lin, col, mat) || mat[lin][col] == FANTASMA);

        mat[fantasma[i].lin][fantasma[i].col] = VAZIO;
        fantasma[i].lin = lin;
        fantasma[i].col = col;
        mat[fantasma[i].lin][fantasma[i].col] = fantasma[i].icone;

    }

}

template<typename T>
void MostrarMapa(T mat[TAM][TAM])
{
    int lin, col;

    for(lin = 0; lin<TAM; lin++){
        for(col = 0; col<TAM ; col++){
            cout<<mat[lin][col];
        }
        cout<<endl;
    }
}

void EscolherDificuldade(char &dificuldade)
{
    bool entrada = false;
    int ascii;

    while(!entrada){
        cout<<"Escolha a dificuldade: "<<endl;
        cout<<"1. Fácil"<<endl;
        cout<<"2. Médio"<<endl;
        cout<<"3. Difícil"<<endl;
        cout<< endl <<"Digite uma opção: ";
        if (!(cin >> dificuldade)) break;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        ascii = (int) dificuldade;

        if(ascii < 49 || ascii > 51){
            cout<<"Digite uma opção entre 1 e 3."<< endl <<endl;
            continue;
        }else entrada = true;
    }
}

template<typename T>
int PararJogo(Personagem<T> &heroi, Personagem<T> fantasmas[], int numFantasmas, Item<T> &pilula)
{

    int qtd = 0;
    for(int i = 0; i < numFantasmas; i++)
    {
        if(fantasmas[i].vivo == true)
        {
            qtd ++;
        }
    }

    if (heroi.vivo == false)
    {
        return 0;

    }else if (pilula.quantidade == 0 && qtd > 0)
    {
        return 0;
    }else if (qtd == 0)
    {
        return 1;
    }
    else{
        return 2;
    }
}

int CalcularPontuacao(int kills, long int tempo, char dificuldade, int status)
{
    int pontos = 0;

    if (status == 1)
    {
        switch (dificuldade)
        {
        case '1':
            if (tempo <= 300) {
                pontos = (300 - tempo) * 50;
            }
            break;
        case '2':
            if (tempo <= 240) {
                pontos = (240 - tempo) * 50;
            }
            break;
        case '3':
            if (tempo <= 120) {
                pontos = (120 - tempo) * 50;
            }
            break;
        }
    }

    pontos += kills * 200;

    return pontos;

}

void RegistrarPontuacao(Ranking rank[], int pontuacao, double tempo, string nivel, char dificuldade, int status)
{

    string nome;
    static int jogadores = 0;
    do{
        cout << "Digite seu nome (máximo 10 caracteres, sem espaços): ";
        if (!(cin >> nome)) break;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if(nome.length() > 10){
            cout << "Nome muito longo! Tente novamente." << endl << endl;
            continue;
        }
        if(nome.length() == 0){
            cout << "Nome inválido! Tente novamente." << endl << endl;
            continue;
        }

    }while(nome.length() == 0 || nome.length() > 10);

    rank[jogadores].nome = nome;
    rank[jogadores].pontuacao = CalcularPontuacao(pontuacao, tempo, dificuldade, status);
    rank[jogadores].tempo = tempo;
    rank[jogadores].dificuldade = nivel;
    cout << "Pontuação registrada com sucesso!" << endl;
    cout << "Sua pontuação: " << rank[jogadores].pontuacao << endl;
    jogadores++;

}

void OrdenarRanking(Ranking rank[])
{
    for (int i = 0; i < MAX_RANKING - 1; i++)
    {
        if(rank[i].nome == "") break;

        for (int j = i + 1; j < MAX_RANKING; j++)
        {
            if(rank[j].nome == "") break;

            if (rank[j].pontuacao > rank[i].pontuacao)
            {
                Ranking temp = rank[i];
                rank[i] = rank[j];
                rank[j] = temp;
            }
        }
    }
}

void MostrarRanking(Ranking rank[])
{
    OrdenarRanking(rank);
    cout<<"=============================== RANKING DO JOGO ==============================="<<endl;
    cout<<left<<setw(10)<<"POSIÇÃO |"<<setw(20)<<" NOME DO JOGADOR |"<<setw(15)<<" PONTUAÇÃO "<<setw(15)<<"| TEMPO (segundos) "<<setw(15)<<"| NÍVEL"<<endl;
    cout<<"==============================================================================="<<endl;
    for (int i = 0; i < MAX_RANKING; i++)
    {
        if (rank[i].nome == "")
            break;
        else
            cout <<left<<setw(10)<< i+1 <<setw(22)<< rank[i].nome << setw(17) << rank[i].pontuacao << setw(14)<< rank[i].tempo<<setw(7)<< rank[i].dificuldade <<endl;

    }
    cout<<"===============================================================================";
    cout << endl;

}

void CapaJogo()
{
    cout
        << "\t\t ____   _    ____ __  __    _    _   _ \n"
        << "\t\t|  _ \\ / \\  / ___|  \\/  |  / \\  | \\ | |\n"
        << "\t\t| |_) / _ \\| |   | |\\/| | / _ \\ |  \\| |\n"
        << "\t\t|  __/ ___ \\ |___| |  | |/ ___ \\| |\\  |\n"
        << "\t\t|_| /_/   \\_\\____|_|  |_/_/   \\_\\_| \\_|\n";
    cout << endl;
    system("pause");
    system("cls");
}

template<typename T>
void RodarJogo(T mat[TAM][TAM],  Personagem<T> &heroi, Personagem<T> fantasmas[], Item<T> &pilula, char dificuldade, Ranking rank[])
{
    string nivel;
    int numFantasmas = 0;
    int kills = 0;
    switch (dificuldade)
    {
    case '1':
        nivel = "Fácil";
        pilula.quantidade = 10;
        numFantasmas = 3;
        PosicionarPersonagens(mat, fantasmas, 3, heroi);
        PosicionarItem(mat, pilula);
        break;
    case '2':
        nivel = "Médio";
        pilula.quantidade = 8;
        numFantasmas = 5;
        PosicionarPersonagens(mat, fantasmas, 5, heroi);
        PosicionarItem(mat, pilula);
        break;
    case '3':
        nivel = "Difícil";
        pilula.quantidade = 5;
        numFantasmas = 6;
        PosicionarPersonagens(mat, fantasmas, 6, heroi);
        PosicionarItem(mat, pilula);
        break;
    default:
        return;
        break;
    }

    time_t inicio, fim;
    time(&inicio);

    do
    {
        cout << "Dificuldade: " << nivel << endl;
        MostrarMapa(mat);

        string poder = heroi.bomba ? "Ativo" : "Inativo";

        cout << endl << endl << "Pilulas restantes: " << pilula.quantidade << " | Bomba: " << poder <<endl;
        char acao;
        cout << "Mover (WASD) ou Ativar Bomba (B): ";
        if (!(cin >> acao)) break;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        acao = tolower(acao);

        if(acao != CIMA && acao != BAIXO && acao != ESQUERDA && acao != DIREITA && acao != BOMBA){
            cout << endl << "Ação inválida! Tente novamente." << endl;
            system("pause");
            system("cls");
            continue;
        }

        if (acao == 'b')
        {
            if (heroi.bomba == true)
            {
                kills += AcionarBomba(heroi, pilula, fantasmas, numFantasmas, mat);
                Movimentar(fantasmas, numFantasmas, mat);
                VerificarColisao(heroi, fantasmas, numFantasmas, pilula, mat);

            }else
            {
                Movimentar(fantasmas, numFantasmas, mat);
                VerificarColisao(heroi, fantasmas, numFantasmas, pilula, mat);
            }

        }else
        {
            Movimentar(acao, heroi, mat);
            VerificarColisao(heroi, fantasmas, numFantasmas, pilula, mat);
            Movimentar(fantasmas, numFantasmas, mat);
            VerificarColisao(heroi, fantasmas, numFantasmas, pilula, mat);
        }
        system("cls");


    } while (PararJogo(heroi, fantasmas, numFantasmas, pilula) == 2);

    time(&fim);

    cout << "Dificuldade: " << nivel << endl;
    MostrarMapa(mat);

    long int tempoJogado = difftime(fim, inicio);
    cout << endl << "Tempo de jogo: " << tempoJogado << " segundos." << endl;
    cout << "Fantasmas eliminados: " << kills << endl;

    int status = PararJogo(heroi, fantasmas, numFantasmas, pilula);

    if (status == 0)
    {
        cout << "Você perdeu!" << endl;
    } else if (status == 1)
    {
        cout << "Você venceu!" << endl;
    }
    cout << endl;
    system("pause");
    cout << endl;
    RegistrarPontuacao(rank, kills, tempoJogado, nivel, dificuldade, status);
    cout << endl;
    ResetarObjetos(mat, heroi, fantasmas, numFantasmas, pilula);
    system("pause");
    system("cls");
}

int main() {

    system("chcp 65001");
    system("cls");

    CapaJogo();

    string mapa[TAM][TAM];
    Personagem<string> heroi;
    Personagem<string> fantasmas[TOTAL_FANTASMAS];
    Item<string> pilula;
    Ranking rank[MAX_RANKING];

    bool fim = false;
    char opcao, dificuldade = '1';

    while(!fim){
        cout <<"===== MENU ====="<< endl;
        cout << "1. Jogar" << endl;
        cout << "2. Mudar dificuldade"<< endl;
        cout << "3. Ranking"<< endl;
        cout << "4. Sobre"<< endl;
        cout << "5. Sair" << endl;

        bool entrada = false;
        while(!entrada){

            cout<< endl <<"Digite uma opção: ";
            if (!(cin >> opcao)) break;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            int ascii = (int) opcao;

            if(ascii < 49 || ascii > 53){
                cout<< endl << "Digite uma opção entre 1 e 5."<<endl;
                system("pause");
                continue;
            }else entrada = true;
        }
        system("cls");

        switch(opcao){
            case '1': {
                CriarMapa(mapa);
                RodarJogo(mapa, heroi, fantasmas, pilula, dificuldade, rank);
                system("cls");
                break;
            }

            case '2': {
                EscolherDificuldade(dificuldade);
                cout<< endl <<"Dificuldade alterada com sucesso!"<< endl << endl;
                system("pause");
                system("cls");
                break;
            }

            case '3':{
                MostrarRanking(rank);
                system("pause");
                system("cls");
                break;
            }

            case '4': {
                cout << "\tUniversidade do Vale do Itajaí - UNIVALI" << endl
                            << "\t\tEscola Politécnica  - POLI" << endl

                            << "\nCurso: Ciência da Computação" << endl
                            << "Disciplina: Algoritmos e Programação II" << endl

                            << "\n\tEquipe de Desenvolvimento:" << endl

                            << "Alunos:" << endl
                            << "Guilherme Krieger Ferreira" << endl
                            << "Thifany Ribeiro Rodrigues" << endl
                            << "Wagner Atoguia Lima Junior" << endl

                            << "\nProfessor:" << endl
                            << "Welington Carvalho Gadelha" << endl

                            << "\nLocal/Data da produçãoo: Itajaí-SC, Setembro/2025." << endl << endl;
                system("pause");
                system("cls");
                break;
            }
            case '5': {
                    fim = true;
                    break;
            }
        }
    }

	return 0;
}
