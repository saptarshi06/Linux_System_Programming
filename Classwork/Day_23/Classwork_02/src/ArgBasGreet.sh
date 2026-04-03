#!/bin/bash
read -p "Enter your name: " name
count=$((count+1))
read -p "Enter age: " age
count=$((count+1))

echo "Hi $name"
echo "Age is just a number, although yours is $age !!"
echo ""
echo "Total number of inputs $count"


