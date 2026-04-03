#!/bin/bash

echo "First args/ file name: $0"
echo "No of args passed: $#"

echo "First arg to shell: $1"
echo "Second arg to shell: $2"

echo "Quoted values: $@"
echo "Quoted values: $*"

for args in $@
do
	echo "Arg $args"
done

# $? - indicate the exit status of the previous command

echo $?

echo "Your path is : $PATH"

gVar=10

a_function(){
	localVar=20
	echo "local variable value: $localVar"
	echo "global variable value: $gVar"
}

a_function

echo "Gvar: $gVar"
echo "Local var: $localVar"
