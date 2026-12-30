# CNC Board V1

Primeira fundação compilável do controlador de micro-usinagem por camadas para CNC 3018 Pro.

## Estado atual

- Núcleo geométrico com ajuste de plano por mínimos quadrados e transformação XY rotacionada.
- Geração de raster em zigue-zague com margem e raio da ferramenta.
- Seleção de tipo de trajetória: raster em zigue-zague ou contorno, persistida no perfil.
- Controle de limite e acumulação de camadas; a camada seguinte não é iniciada automaticamente.
- Simulação não altera o histórico; o registro de uma camada exige confirmação explícita.
- Simulador GRBL isolado, sem movimento físico e com spindle bloqueado.
- Perfis JSON versionados.
- Interface Qt em português, modo escuro industrial e visualização 2D da trajetória.
- Testes automatizados para plano, rotação, limites, camadas e perfis.

O botão de simulação usa pontos geométricos de teste e não representa calibração física. A conexão serial real, câmera, validação de firmware e execução supervisionada serão adicionadas nas próximas etapas; nenhuma coordenada antiga libera usinagem automaticamente.

## Compilação

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
./build/cnc-board
```

## Windows

O workflow `.github/workflows/windows.yml` compila a versão x64 com Visual Studio 2022, executa os testes e publica um artefato com as DLLs do Qt através do `windeployqt`. A primeira compilação Windows ocorrerá no GitHub Actions após o projeto ser enviado a um repositório.

## Candle analisado

Fonte local: `/home/testeia/Projetos/Candle`

Commit analisado: `0c28124394290d00d5b5c2eac94ca0de651f8de2` (branch master, 2026-11-21). O Candle é GPL-3.0 e fornece uma base madura para serial GRBL, parser G-code, visualização e heightmap. A integração futura deverá manter os avisos, licença e código-fonte correspondente quando código GPL for incorporado.
