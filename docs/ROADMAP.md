# Bunseki --- Roadmap

## 1. C++ Library

-   [ ] Separar o núcleo C++ das bindings Python.
-   [ ] Criar uma API pública C++ independente de Python.
-   [ ] Gerar biblioteca estática (`.lib` / `.a`).
-   [ ] Gerar biblioteca dinâmica/compartilhada (`.dll` / `.so` /
    `.dylib`).
-   [ ] Organizar e instalar os headers públicos.
-   [ ] Configurar a instalação e exportação dos targets do CMake.
-   [ ] Disponibilizar integração via `find_package(Bunseki)`.
-   [ ] Dar suporte a integração via `FetchContent`.
-   [ ] Criar exemplos de uso da biblioteca em C++.
-   [ ] Implementar a inferência C++ do módulo `Perception`, utilizando
    os pesos treinados em Python.
-   [ ] Documentar a API C++.

## 2. Single-header distribution --- Bunsekish

-   [ ] Criar a distribuição single-header amalgamated.
-   [ ] Desenvolver um processo de geração automática do header.
-   [ ] Garantir que o header gerado inclua os componentes necessários
    do Bunseki.
-   [ ] Definir como as dependências externas serão tratadas.
-   [ ] Criar exemplos de uso do Bunsekish.
-   [ ] Documentar a distribuição single-header.
-   [ ] Testar o header gerado.

## 3. Cross-platform support

-   [ ] Remover caminhos e configurações específicos do Windows do
    CMake.
-   [ ] Garantir builds no Windows x64.
-   [ ] Adicionar suporte a Linux x86-64.
-   [ ] Adicionar suporte a macOS (Intel e Apple Silicon).
-   [ ] Validar dependências nativas em cada plataforma.
-   [ ] Configurar builds automatizados para as plataformas suportadas.
-   [ ] Gerar wheels Python para Windows, Linux e macOS.
-   [ ] Testar instalação e importação do pacote em cada plataforma.
-   [ ] Documentar plataformas e versões de Python suportadas.

## 4. Analysis & Transform

-   [ ] Adicionar novas funcionalidades ao módulo `Analysis`.
-   [ ] Adicionar novas funcionalidades ao módulo `Transform`.
-   [ ] Melhorar a precisão e a confiabilidade das análises existentes.
-   [ ] Melhorar a performance das operações.
-   [ ] Expandir as operações disponíveis sobre os samples de áudio.
-   [ ] Revisar casos extremos e entradas inválidas.
-   [ ] Adicionar testes para as novas funcionalidades.
-   [ ] Atualizar a documentação dos módulos.

## 5. Python

-   [ ] Manter a API Python da versão 0.1 compatível sempre que
    possível.
-   [ ] Fazer as bindings Python utilizarem o núcleo C++ independente.
-   [ ] Atualizar os wheels para as novas plataformas.
-   [ ] Testar instalação limpa via `pip`.
-   [ ] Testar os recursos principais após a instalação do pacote.
-   [ ] Atualizar a documentação e os exemplos Python.
-   [ ] Executar os testes de regressão antes da release.

------------------------------------------------------------------------

## Release checklist

-   [ ] Todos os testes C++ passam.
-   [ ] Todos os testes Python passam.
-   [ ] Builds estáticos e dinâmicos foram validados.
-   [ ] Bunsekish foi gerado e testado.
-   [ ] Builds multiplataforma foram validados.
-   [ ] Wheels e source distribution foram gerados.
-   [ ] README e documentação foram atualizados.
-   [ ] Versão atualizada para `0.2.0`.
-   [ ] Criar a GitHub Release `v0.2.0`.
-   [ ] Publicar `pybunseki` no PyPI.
