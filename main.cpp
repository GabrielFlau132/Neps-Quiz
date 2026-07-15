#include <fstream>
#include <string>
#include <iostream>
#include <vector>
#include <cctype>
#include <algorithm>

using namespace std;

struct Questao {
    string enunciado;
    vector<string> alternativas;
    char resposta_correta;
};

int main(){
    ifstream arq("perguntas.txt");
    string linha;

    if (!arq.is_open()) {
        cout << "Erro: Arquivo 'perguntas.txt' nao encontrado ou invalido." << endl;
        exit(1);
    }
    vector<string> linhas;

    while (getline(arq, linha)) {
        linhas.push_back(linha);
    }

    size_t pos = 0, total = 0, acertos = 0;

    while (pos + 6 <= linhas.size()) {
        Questao q;
        q.enunciado = linhas[pos++];
        total++;

        for (int i = 0; i < 4; i++) {
            q.alternativas.push_back(linhas[pos++]);
        }
        q.resposta_correta = linhas[pos++][0];
        pos++;

        cout << "Pergunta " << total << ":" << endl;
        cout << q.enunciado << endl;
        cout << endl;

        for (const auto& alt : q.alternativas) {
            cout << alt << endl;
        }

        cout << endl;

        char RespostaUsuario = '.';
        while (not(RespostaUsuario >= 'A' && RespostaUsuario <= 'D')){
            cout << "Digite sua resposta (A-D): ";
            cin >> RespostaUsuario;
            RespostaUsuario = toupper(RespostaUsuario);
        }

        if (RespostaUsuario == q.resposta_correta){
            cout << "Resposta Correta :D" << "\n" << endl;
            acertos++;
        }
        else{
            cout << "Resposta errada, a correta era a " << q.resposta_correta << "\n" << endl;
        }
    }

    string usuario;
    cout << "Quiz finalizado!\nVoce acertou " << acertos << " de " << total << " perguntas.\n\n" << endl;
    cout << "Digite seu primeiro nome:" << endl;
    cin >> usuario;

    ifstream users("ranking.txt");
    vector<pair<string, int>> ranking;

    if (!users.is_open()){
        ofstream users("ranking.txt", ios::app);
    }
    else {
        string user;
        int pontos;

        while (users >> user >> pontos) {
            ranking.push_back(make_pair(user, pontos));
        }
    }

    bool existente = false;
    for (auto& jogador : ranking) {
        if (jogador.first == usuario) {
            if (acertos > jogador.second){
                jogador.second = acertos;
            }
            existente = true;
        }

    }

    if (!existente) {
        ranking.push_back(make_pair(usuario, acertos));
    }

    users.close();

    ofstream save("ranking.txt");

    sort(ranking.begin(), ranking.end(), [](pair<string, int> a, pair<string, int> b){return a.second > b.second;});

    for (const auto& jogador : ranking) {
        save << jogador.first << " " << jogador.second << endl;
    }
    save.close();

    cout << "\n--- Ranking ---\n" << endl;

    for (const auto& jogador : ranking) {
        cout << jogador.first << " - " << jogador.second << " pontos" << endl;
    }

    return 0;
}
