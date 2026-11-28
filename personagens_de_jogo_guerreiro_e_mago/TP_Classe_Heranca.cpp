#include<iostream>
#include<string>
#include<random>

#define VIDA_GUERREIRO 150
#define VIDA_MAGO 90
#define RECUPERAR_VIDA 10

using namespace std;

// Classe Base Personagem
class Personagem{
	protected: // Def dos atributos protegidos
		string nome;
		int ataque;
		int vida;
		int vidaMaxima;
	public: // Def do construtor e métodos públicos
		Personagem(string nome, int ataque, int vidaMaxima);
		string getNome();
		int getVida();
		int getVidaMaxima();
		int getAtaque();
		bool estaVivo();
		int atacar();
		int receberDano(int dano);
		int recuperarVida(int pontos);
};

// Sub-classe Guerreiro da Classe Base Personagem
class Guerreiro : public Personagem{
	public: // Def do construtor público
	// O construtor recebe nome e ataque base, álem de definir a vida máxima do Guerreiro
		Guerreiro(string nome, int ataque) : Personagem(nome, ataque, VIDA_GUERREIRO) {} 
};

// Sub-classe Mago da Classe Base Personagem
class Mago : public Personagem{
	private: // Def dos atributos privados
		int ultimoEfeito;
		int ultimoDano;
	public: // Def do construtor e métodos públicos
		Mago(string nome, int ataque);
		int atacar();
		int getUltimoEfeito();
		int getUltimoDano();
};

/* Construtor da Classe Base, recebendo o nome, ataque e vida máxima dos personagens
OBS: fora do parênteses = refere-se aos atributos da classe Personagem
	 dentro do parênteses = parâmetros do construtor */
Personagem::Personagem(string nome, int ataque, int vidaMaxima)
	: nome(nome), ataque(ataque), vida(vidaMaxima), vidaMaxima(vidaMaxima) {}
	
/* Construtor da classe do Mago, recebendo nome e ataque base, além de definir
a vida máxima, o último efeito em -1 e o último dano em 0 */
Mago::Mago(string nome, int ataque) 
			: Personagem(nome, ataque, VIDA_MAGO), ultimoEfeito(-1), ultimoDano(0) {}
	
// Atributos da Classe Base
string Personagem::getNome(){
	return nome;
}

int Personagem::getVida(){
	return vida;
}

int Personagem::getVidaMaxima(){
	return vidaMaxima;
}

int Personagem::getAtaque(){
	return ataque;
}

bool Personagem::estaVivo(){
	return vida>0;
}

// Retorna o valor do ataque caso o personagem esteja vivo
int Personagem::atacar(){
	return estaVivo() ? ataque : 0; 
}

/* Retorna o valor do dano recebido, no qual está condicionado se o valor do dano 
é positivo e se este não ultrapassa o limite inferior da vida do personagem */
int Personagem::receberDano(int dano){
	if(dano>0){
		int perdido = (dano>=vida) ? vida : dano;
		vida -= perdido;
		return perdido;
	}else
		return 0;
}

/* Retorna o valor da vida recuperada, no qual está condicionado se o valor dos pontos
é positivo e se este não ultrapassa o limite superior da vida do personagem*/
int Personagem::recuperarVida(int pontos){
	if(estaVivo() && pontos>0){
		int recuperada = (vida+pontos) >= vidaMaxima ? (vidaMaxima - vida) : pontos;	
		vida += recuperada;
		return recuperada;
	}
	else
		return 0;	
}

// Atributos da Classe do Mago
int Mago::atacar(){
	if(estaVivo()){
		static mt19937 gerador(42); // gerador de n° aleatórios
		ultimoEfeito = gerador() % 4; // utilizado para def o efeito do mago
		switch(ultimoEfeito){
			case 0:
				ultimoDano = ataque;
				return ultimoDano;
			case 1:
				ultimoDano = ataque*2;
				return ultimoDano;
			case 2:
				recuperarVida(RECUPERAR_VIDA);
				ultimoDano = ataque;
				return ultimoDano;
			case 3:
				ultimoDano = 0;
				return ultimoDano;
		}
	}else
		return -1;	
}

int Mago::getUltimoEfeito(){
	return ultimoEfeito;
}

int Mago::getUltimoDano(){
	return ultimoDano;
}


int main(){
	int atqMago, atqGuerreiro; // Valores de entrada
	cin >> atqMago >> atqGuerreiro;
	
	Mago mago("Gandolf", atqMago);
	Guerreiro guerreiro("Kratos", atqGuerreiro);
	
	cout << "Vida Máxima do Mago " << mago.getNome() << ": " << mago.getVidaMaxima() << endl;
	cout << "Vida Máxima do Guerreiro " << guerreiro.getNome() << ": " << guerreiro.getVidaMaxima() << endl;
	
	
	// Loop das rodadas da batalha, no qual só para se algum personagem está falecido
	while(mago.estaVivo() && guerreiro.estaVivo()){
		
		guerreiro.receberDano(mago.atacar());
		cout << "O mago atacou com o efeito " << mago.getUltimoEfeito() << " com dano igual a " << mago.getUltimoDano() << ".\n";
		cout << "Vida restante do Mago: " << mago.getVida() << endl;
		cout << "Vida restante do Guerreiro: " << guerreiro.getVida() << endl;
		
		mago.receberDano(guerreiro.atacar());
		cout << "Vida restante do Mago: " << mago.getVida() << endl;
		cout << "Vida restante do Guerreiro: " << guerreiro.getVida() << endl;
	}
	
	// Printa qual foi o personagem vencedor
	if(guerreiro.estaVivo())
		cout << "O Guerreiro " << guerreiro.getNome() << " venceu a disputa.";
	else
		cout << "O Mago " << mago.getNome() << " venceu a disputa.";
	
	return 0;
}