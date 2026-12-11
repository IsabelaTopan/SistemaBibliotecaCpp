#include <iostream>
using namespace std;
#include <vector>
#include <cctype>

string transformar(string texto)
{
    for (int i = 0; i < texto.size(); i++)
    {
        texto[i] = tolower(texto[i]);
    }
    return texto;
}

bool textoSemNumero(string texto)
{
    for (int i = 0; i < texto.size(); i++)
    {
        if (isdigit(texto[i]))
        {

            return false;
        }
    }
    return true;
}

string validarTexto()
{
    string texto;
    getline(cin, texto);

    while (textoSemNumero(texto) == false)
    {
        cout << "Texto invalido! Digite novamente (apenas letras) \n";
        getline(cin, texto);
    }
    return texto;
}

int lernumerop()
{
    int numero;
    while (true)
    {
        cin >> numero;
        if (cin.fail())
        {
            cout << "Digite um número positivo: \n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (numero <= 0)
        {
            cout << "Digite um número positivo: \n";
            continue;
        }
        return numero;
    }
}

class Livro
{
private:
    string titulo;
    int paginas;
    string genero;
    int classificacaoIndivativa;
    string autor;
    bool emprestado;

public:
    Livro(string t, int p, string g, int ci, string a)
    {
        titulo = t;
        genero = g;
        if (p > 0)
        {
            paginas = p;
        }
        autor = a;
        if (ci > 0)
        {
            classificacaoIndivativa = ci;
        }
        emprestado = false;
    }

    string getTitulo()
    {
        return titulo;
    }

    void emprestar()
    {
        emprestado = true;
    }

    void devolver()
    {
        emprestado = false;
    }

    bool getemprestado()
    {
        return emprestado;
    }

    void mostrarDados()
    {
        cout << "\n=========lista=========\n"
             << "\nTitulo: " << titulo
             << "\nPaginas: " << paginas
             << "\nGenero: " << genero
             << "\nAutor: " << autor
             << "\nClassificalao indicativa: " << classificacaoIndivativa;
        cout << "\nEmprestado: " << (emprestado ? "sim" : "Nao");
    }
};

class Usuario
{
private:
    string nome;
    int idade;

public:
    Usuario(string n, int i)
    {
        nome = n;
        if (i > 0)
        {
            idade = i;
        }
    }

    string getNome()
    {
        return nome;
    }

    void mostrarDados()
    {
        cout << "\n=========Usuarios=========\n"
             << "\nNome: " << nome
             << "\nIdade: " << idade;
    }
};

enum Escolha
{

    CADASTRAR_LIVRO = 1,
    CADASTRAR_USUARIO,
    EMPRESTAR,
    DEVOLVER,
    LISTAR_LIVROS,
    LISTAR_USUARIOS,
    PESQUISAR,
    SAIR

};

class Biblioteca
{
private:
    vector<Livro> livros;
    vector<Usuario> usuarios;

public:
    void cadastrarLivro()
    {
        string titulo, autor, genero;
        int paginas;
        int classificacaoIndivativa;
        bool encontrar = false;

        cout << "Titulo: \n";
        cin.ignore();
        getline(cin, titulo);
        titulo = transformar(titulo);

        for (int i = 0; i < livros.size(); i++)
        {
            if (livros[i].getTitulo() == titulo)
            {
                encontrar = true;
                cout << "Livro já cadastrado! \n";
            }
        }

        if (!encontrar)
        {
            cout << "Paginas: \n";
            paginas = lernumerop();
            cout << "Genero: \n";
            cin.ignore();
            textoSemNumero(genero);
            genero = validarTexto();
            genero = transformar(genero);
            cout << "Autor: \n";
            textoSemNumero(autor);
            autor = validarTexto();
            autor = transformar(autor);
            cout << "Classificacao indicativa: \n";
            classificacaoIndivativa = lernumerop();
            livros.push_back(Livro(titulo, paginas, genero, classificacaoIndivativa, autor));
        }
    }
    void cadastrarUsuario()
    {
        string nome;
        int idade;
        bool encontrar = false;

        cout << "Nome completo: \n";
        cin.ignore();
        textoSemNumero(nome);
        nome = validarTexto();
        nome = transformar(nome);
        for (int i = 0; i < usuarios.size(); i++)
        {
            if (usuarios[i].getNome() == nome)
            {
                encontrar = true;
                cout << "Usuário já cadastrado! \n";
            }
        }
        if (!encontrar)
        {
            cout << "Idade: \n";
            idade = lernumerop();
            usuarios.push_back(Usuario(nome, idade));
        }
    }

    void emprestar()
    {
        bool encontrar = false;
        string nomeusuario, nomelivro;
        cout << "Digite seu nome completo: \n";
        cin.ignore();
        
        textoSemNumero(nomeusuario);
        nomeusuario = validarTexto();

        nomeusuario = transformar(nomeusuario);
        for (int i = 0; i < usuarios.size(); i++)
        {
            if (usuarios[i].getNome() == nomeusuario)
            {
                encontrar = true;
                cout << "Digite o livro: \n";
                getline(cin, nomelivro);

                nomelivro = transformar(nomelivro);
                for (int j = 0; j < livros.size(); j++)
                {
                    if (livros[j].getTitulo() == nomelivro)
                    {

                        if (!livros[j].getemprestado())
                        {
                            livros[j].emprestar();
                            cout << "Livro emprestado com sucesso! \n";
                        }
                        else
                        {
                            cout << "Livro indisponivel! \n";
                        }
                    }
                }
            }
        }
        if (!encontrar)
        {
            cout << "Usuario nao cadastrado! \n";
        }
    }

    void devolver()

    {
        string nomelivro;
        cout << "Digite o nome do livro: \n";
        cin.ignore();
        getline(cin, nomelivro);

        nomelivro = transformar(nomelivro);
        for (int i = 0; i < livros.size(); i++)
        {
            if (livros[i].getTitulo() == nomelivro)
            {
                livros[i].devolver();
                cout << "Livro devolvido com sucesso! \n";
            }
        }
    }

    void listarLivros()
    {
        for (int i = 0; i < livros.size(); i++)
        {
            livros[i].mostrarDados();
        }
    }

    void listarUsuarios()
    {
        for (int i = 0; i < usuarios.size(); i++)
        {
            usuarios[i].mostrarDados();
        }
    }

    void pesquisar()
    {
        string nomelivro;
        bool encontrar = false;
        cout << "Digite o livro: \n";
        cin.ignore();
        getline(cin, nomelivro);

        nomelivro = transformar(nomelivro);
        for (int i = 0; i < livros.size(); i++)
        {
            if (livros[i].getTitulo() == nomelivro)
            {
                encontrar = true;
                cout << "livro encontrado! \n";
                cout << "Emprestado: " << (livros[i].getemprestado() ? "Sim" : "Não");
            }
        }
        if (!encontrar)
        {
            cout << "Livro nao encontrado!";
        }
    }
};

int main()
{
    Biblioteca biblioteca;

    int Escolha;

    do
    {
        cout << "\n========= MENU =========\n";
        cout << "1 - Cadastrar livro\n";
        cout << "2 - Cadastrar usuario\n";
        cout << "3 - Emprestar\n";
        cout << "4 - Devolver \n";
        cout << "5 - Listar livros\n";
        cout << "6 - Listar usuarios\n";
        cout << "7 - Pesquisar\n";
        cout << "8 - Sair \n";

        cin >> Escolha;

        switch (Escolha)
        {
        case CADASTRAR_LIVRO:
            biblioteca.cadastrarLivro();

            break;

        case CADASTRAR_USUARIO:
            biblioteca.cadastrarUsuario();

            break;

        case EMPRESTAR:
            biblioteca.emprestar();

            break;

        case DEVOLVER:
            biblioteca.devolver();

            break;

        case LISTAR_LIVROS:
            biblioteca.listarLivros();

            break;

        case LISTAR_USUARIOS:
            biblioteca.listarUsuarios();

            break;

        case PESQUISAR:
            biblioteca.pesquisar();

            break;

        case SAIR:
            cout << "Encerrando sistema...";

            break;

        default:
            cout << "Opção inválida \n";

            break;
        }

    } while (Escolha != SAIR);

    return 0;
}

