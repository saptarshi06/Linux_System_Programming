#!/bin/bash

echo "Enter a value"
read val

if [ $val -eq 20 ]; then
	echo "Value is equal to 20"
elif [ $val -eq 10 ]; then
	echo "Value is equal to 10"
else
	echo "Value not found"
fi
