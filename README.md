## 🛒 Sistema de Carrinho de Compras — POO com Interfaces em C++

Sistema de gerenciamento de carrinhos de compras desenvolvido em **C++** aplicando os pilares da **Programação Orientada a Objetos (POO)**. O projeto modela diferentes perfis de compra (**Carrinho Comum** e **Carrinho Premium**) utilizando interfaces, classes abstratas, herança, polimorfismo em tempo de execução e registro completo de histórico de transações.

Projeto desenvolvido como avaliação prática no curso de **Bacharelado em Ciência da Computação** do **Instituto Federal de Educação, Ciência e Tecnologia do Ceará (IFCE) — Campus Tianguá**.

---
 
## 📐 Arquitetura e Modelagem UML

O sistema foi projetado separando **contratos de comportamento (interfaces)** da **implementação base (classe abstrata)** e das **regras específicas de negócio (subclasses)**:

* **`IOperacoesCarrinho` (Interface):** Define o contrato fundamental de manipulação do carrinho por meio de métodos puramente virtuais (`= 0`): `adicionarItem()`, `removerItem()`, `consultarTotal()` e `exibirCarrinho()`.
* **`IDesconto` (Interface):** Define a capacidade de aplicação de desconto (`aplicarDesconto()`), implementada exclusivamente por carrinhos elegíveis.
* **`Carrinho` (Classe Abstrata):** Realiza `IOperacoesCarrinho`, centraliza os atributos comuns (`codigo`, `cliente`, `total`, `itens`, `historico`) e implementa a lógica compartilhada de remoção de itens, consulta de saldo e auditoria de transações.
* **`CarrinhoComum` (Subclasse):** Herda de `Carrinho` e impõe um teto máximo de itens (`limiteItens`), bloqueando novas adições quando o limite é atingido.
* **`CarrinhoPremium` (Subclasse):** Herda de `Carrinho` e realiza `IDesconto`. Permite adicionar produtos sem restrição de quantidade e aplica desconto percentual (`taxaDesconto`) sobre o valor total da compra.

---

## ⚙️ Funcionalidades do Sistema

A aplicação conta com um menu interativo via terminal com as seguintes operações:

1. **Cadastrar Carrinho Comum:** Cria um carrinho identificado por código único e cliente, definindo um limite máximo de itens permitidos.
2. **Cadastrar Carrinho Premium:** Cria um carrinho sem limite de quantidade de itens, configurado com uma taxa percentual de desconto.
3. **Adicionar Produto:** Insere itens informando nome, preço unitário e quantidade, validando limites (no caso do Comum) e atualizando o total automaticamente.
4. **Remover Produto:** Localiza o item pelo nome dentro do carrinho, recalcula o valor total e atualiza a lista.
5. **Consultar Total:** Exibe o valor acumulado atual do carrinho selecionado.
6. **Exibir Carrinho e Histórico:** Apresenta todos os itens adicionados, dados do cliente, total atual e o log cronológico completo de todas as operações realizadas.
7. **Aplicar Desconto:** Verifica via polimorfismo (`dynamic_cast<IDesconto*>`) se o carrinho possui suporte à interface de desconto e reduz o valor total no Carrinho Premium.
8. **Listar Carrinhos Cadastrados:** Exibe um resumo de todos os carrinhos ativos em memória.

---

## 🛠️ Conceitos e Tecnologias Aplicados

* **Linguagem:** C++ (padrão C++11 ou superior)
* **Paradigma:** Programação Orientada a Objetos (POO)
* **Recursos da Linguagem:**
  * Classes abstratas e métodos puramente virtuais (`= 0`)
  * Herança múltipla de interfaces (`public Carrinho, public IDesconto`)
  * Polimorfismo dinâmico com ponteiros base (`vector<Carrinho*>`) e conversão segura em tempo de execução (`dynamic_cast`)
  * Gerenciamento manual de memória dinâmica (`new` e `delete`) com destrutores virtuais para prevenção de *memory leaks*
  * Containers e manipulação de strings da STL (`std::vector`, `std::string`, `std::ostringstream`)

---

## 🚀 Como Compilar e Executar

Certifique-se de possuir um compilador C++ instalado (como **GCC/G++**, **Clang** ou **MSVC**).

1. **Clone o repositório ou baixe o código-fonte:**
   ```bash
   git clone [https://github.com/P4dro-Dev/carrinho-compras-poo-cpp.git](https://github.com/P4dro-Dev/carrinho-compras-poo-cpp.git)
   cd carrinho-compras-poo-cpp
Compile o projeto:

```
Bash
g++ -std=c++11 main.cpp -o carrinho
Execute o programa:

Linux / macOS:

Bash
./carrinho
Windows:

DOS
carrinho.exe

```
