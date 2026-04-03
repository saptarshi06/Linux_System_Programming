#!/bin/bash
for i in {1..10}; do
	echo $i
done

count=1

echo "Below output is from while loop"

while [ $count -le 10 ]; do
	echo "Count=$count"
	((count++))
done


echo "below output is from do until loop"
count=1
until [ $count -ge 5 ]; do
	echo "Count: $count"
	((count++))
done

echo "use of break and continue"

for i in {1..4}; do
	echo "Value: $i"
	if [ $i -eq 3 ]; then
		break
	fi
done

for i in {1..4}; do
	echo "Value: $i"
	if [ $i -eq 3 ]; then
		continue
	fi
done
