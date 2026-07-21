# OLD SCHOOL FPS BASED ON WOLFENSTEIN

> ## EN

## This project is based on ssloy's work ([tiniraycaster](https://github.com/ssloy/tinyraycaster/wiki))

## Progress (so far)


> 1. [x] Part 1 (image/map renderer)
> 2. [ ] Part 2 (texturing walls)
> 3. [ ] Part 3 (populating the world)
> 4. [ ] Part 4 (SDL)

## Notes

The base project is being modified and built upon, some files and code may not be present in the original
or may be heavily altered

**Makefile:** the makefile is working (suprisingly), it does not contain the installation of its dependencies yet.
Some things are hardcoded there, namely the output images' names, do not forget.


> ### Dependencies:
> Necessary:
> - g++ (gcc-g++) (compilador)
> 
> Visual:
> - catimg (CLI image viewer)
> - mdview (CLI .md viewer)
> - magick (.ppm to .jpg conversion)

**Map:** must implement a way to get different maps saved and running, not sure how that will go, but I take it's not so difficult.


**WIP:**

 - implemented a way to display the player's surroundings with make ("make display")
 - maybe will do a video generator of that.



---

> ## PT

## Esse projeto é baseado no trabalho de ssloy ([tiniraycaster](https://github.com/ssloy/tinyraycaster/wiki))

## Progresso (até agora)

> 1. [x] Parte 1 (renderizador de mapa e imagens)
> 2. [ ] Parte 2 (colocando textura nas paredes)
> 3. [ ] Parte 3 (populando mundo)
> 4. [ ] Parte 4 (SDL)

## Notas

O projeto base tá sendo modificado e tal (como deveria, vede autor), tem diferenças entre o projeto base e esse, que podem ser 
gritantes ou não.

**Makefile:** o makefile tá funcinando (milagre mds), mas ele n funfa se as dependências n estiverem lá.

> ### Dependências:
> Necessárias:
> - g++ (gcc-g++) (compilador)
> 
> Visuais:
> - catimg (ver imagem em CLI)
> - mdview (ver o md em CLI)
> - magick (converter .ppm para .jpg)

**Mapa:** tem que dar um jeito de salvar e rodar os mapas no código, vai ser um inferno esse gerenciador de arquivos. 

**Em Progresso:**

 - tem uma animação do personagem rodando agora, não consta no projeto base porque só um louco faria uma animação de debug no
terminal. Eu digo isso, mas o processo é relativamente fácil (se você for masoquista), roda com "make display".
 - talvez faça um vídeo com isso, se o decoder do ffmpeg colaborar.

---
---

> # Current State | Estado Atual

> ### Desc:
>
> First frame rendered.
> 
> primeiro frame renderizado.
>
> ![map.jpg, if you're reading this, there is no current map (or I messed up somewhere, probs)](imgs/frames/output_frames/00000.ppm.jpg)














~~\~A.A.~~


