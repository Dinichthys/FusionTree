# Fusion дерево

## Сборка теста
``` bash
make
```

## Замеры
- Сначала надо прописать в терминале следующие команды для фиксации частоты
``` bash
sudo cpupower frequency-set -u 2010Mhz
sudo cpupower frequency-set -d 1990Mhz
```
- Затем вызвать собранную программу
``` bash
./build/trees
```
- После завершения снятия измерений фиксация сбрасывается командой
``` bash
sudo cpupower frequency-set -g ondemand
```
