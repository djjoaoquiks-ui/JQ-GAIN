# JQ GAIN 🔊 — VST de verdade (código pronto, falta compilar pro Mac)

Meu parceiro, aqui tá o **JQ GAIN em formato VST3** (abre no Ableton, no FL
Studio e em qualquer programa que aceite VST3), com o mesmo som da v1:
**ganho 0 a +24 dB (suavizado, sem clique) → clipper suave → teto em -1 dB**
(ajustável de -3 a 0), bypass e medidor de pico de saída. Visual **preto e dourado premium** (design 1 que tu aprovou): knob GAIN
dourado grande, CEILING menor, medidor L/R dourado e BYPASS — arrasta os
knobs pra cima/baixo pra ajustar.

## Sendo reto: o que já tá pronto e o que falta

✅ **Pronto:** o código completo do plugin (DSP + tela + parâmetros
automatizáveis) e o teste do som — rodei aqui na nuvem e passou tudo:
com +24 dB de ganho o pico trava em **-1,00 dB**, teto -3 respeitado,
bypass sai seco, volume sobe de verdade.

⏳ **Falta 1 passo:** compilar o binário pro teu Mac. Daqui da nuvem (Linux)
não dá pra gerar o VST3 do Mac direto: compilar pra macOS exige o SDK da
Apple, que só existe dentro do Xcode num Mac — não é preguiça, é trava da
Apple mesmo. A saída sem tu mexer no PC é compilar num **Mac na nuvem**
(GitHub Actions, grátis), e o robô já tá configurado nesta pasta.

## O passo que falta (5 min, uma vez só)

1. Cria uma conta/repo no GitHub (pode ser privado) chamado `jq-gain`.
2. Sobe **o conteúdo desta pasta `vst/`** pra raiz do repo
   (o `.github/workflows/build.yml` tem que ficar na raiz).
3. Na aba **Actions** do repo, o build roda sozinho: ele baixa o framework,
   compila num Mac Intel na nuvem e gera o artefato pra baixar.
4. Baixa o artefato do macOS, descompacta e pega o **`JQGain.vst3`**.

> Não quer mexer com GitHub? Me fala que a gente vê outro caminho —
> mas esse é o jeito de compilar pro Mac sem usar o teu PC.

## Como instalar no teu Mac (Big Sur)

1. Copia o **`JQGain.vst3`** pra pasta:
   `~/Library/Audio/Plug-Ins/VST3/`
   (no Finder: menu **Ir → Ir para a pasta…** e cola o caminho)
2. Se o Mac reclamar que é de "desenvolvedor não identificado" (normal em
   plugin sem assinatura paga da Apple), abre o **Terminal** e roda:
   `xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/JQGain.vst3`
3. Abre o **Ableton → Preferências → Plug-Ins**, confirma que **VST3** tá
   ligado e clica em **Re-escanear**. O **JQ GAIN** aparece na lista.
   No FL Studio é o mesmo arquivo, ele acha na varredura de plugins.

O build é Intel com mínimo macOS 10.8, então roda tranquilo no teu
Mac 2014 com Big Sur. VST2 e CLAP saem do mesmo código junto, se quiser.
AU (Logic/GarageBand) ficou pra depois — o suporte no framework ainda tá
em andamento, e VST3 já cobre Ableton + FL.

## Como usar

- **GAIN** (knob dourado grande): sobe devagar, de 2 em 2 dB. Volume sobe, pico não passa do teto.
- **CEILING** (knob dourado menor): deixa em **-1 dB**, teu padrão de master.
- **BYPASS**: compara com e sem, pra confirmar o ganho de verdade.
- **Medidor L/R**: tem que encostar perto do -1 sem passar.

## Por dentro (pra tu saber)

Framework **DPF** (licença ISC, liberada até pra vender depois), que gera
VST3/VST2/CLAP/LV2 do mesmo código e não depende do SDK da Steinberg.
Arquivos: `plugins/JQGain/` (DSP, tela e infos), `tests/test_dsp.cpp`
(o teste do som), `.github/workflows/build.yml` (o robô que compila no Mac
da nuvem) e `JQ-GAIN-vst-fonte.zip` (tudo empacotado pra subir pro GitHub).

⚠️ Honestidade total: o som foi testado aqui, mas o plugin **ainda não foi
aberto num Ableton/FL de verdade** — isso só acontece depois do passo do
GitHub aí em cima. Se der qualquer erro no build ou no Mac, me manda print
que eu corrijo.
