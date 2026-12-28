#!/usr/bin/make -f
# JQ GAIN - Makefile raiz (espera o DPF em ./dpf, ver LEIA-ME.md)

all: dgl plugins

dgl:
	$(MAKE) -C dpf/dgl

plugins:
	$(MAKE) -C plugins/JQGain

features:
	$(MAKE) -C plugins/JQGain features

clean:
	$(MAKE) clean -C plugins/JQGain
	$(MAKE) clean -C dpf/dgl

.PHONY: all dgl plugins features clean
