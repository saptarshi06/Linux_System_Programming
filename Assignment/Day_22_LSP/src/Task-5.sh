#!/bin/bash
read -p "Enter word to be searched: " word
grep -ow "$word" eg1.txt | sort
