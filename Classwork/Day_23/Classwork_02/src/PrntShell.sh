#!/bin/bash

#local variable
name="Basudev"

#global variable using export keyword
export age=22

echo "--= Parent Script =--"
echo "Local variable Name: $name"
echo "Global variable Age: $age"

./ChScript.sh
