#!/bin/bash

count_lines() {
	wc -l "$1"
}

files="eg1.txt eg2.txt eg3.txt"
for file in $files
do
	count_lines "$file"
done
