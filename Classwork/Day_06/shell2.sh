#!/bin/bash

echo "-Program to check voting eligibility-"

read age

if [ $age -ge 18 ]
then
	echo "Go ahead!!"
else
	echo "Not eligible"
fi
