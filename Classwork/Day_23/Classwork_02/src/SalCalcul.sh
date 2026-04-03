#!/bin/bash
read -p "Enter your salary: " salary

echo "HRA: $(echo "scale=2; $salary * .2" | bc)"
echo "DA: $(echo "scale=2; $salary * .15" | bc)"
echo "Gross: $(echo "scale=2; $salary * .65" | bc)"
echo "Total: $salary"
