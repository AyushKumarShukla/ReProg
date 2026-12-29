#!/bin/sh

set -xe

gcc -Wall -Wextra -ggdb -o single_neuron single_neuron.c -lm
gcc -Wall -Wextra -ggdb -o gates gates.c -lm
gcc -Wall -Wextra -ggdb -o xor xor.c -lm
