# Matchmaking

Este projeto implementa um sistema de matchmaking em C++.

## Compilação (usando MinGW e CMake)

1. Abra o terminal na pasta do projeto.
2. Execute os comandos:

```powershell
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```

O executável será gerado na pasta `build`.

## Estrutura dos arquivos
- `Main.cpp`: Função principal do programa
- `Matching.cpp`/`.h`: Lógica de matchmaking
- `ObjectAccessor.cpp`/`.h`: Acesso a objetos auxiliares
- `Player.h`, `Rank.h`: Definições de jogador e ranking

## Requisitos
- [CMake](https://cmake.org/)
- [MinGW](http://www.mingw.org/)

## Licença
Este projeto está sob a licença MIT.
