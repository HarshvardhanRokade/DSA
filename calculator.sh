#!/bin/bash

echo "Enter first number:"
read a

echo "Enter second number:"
read b

echo "Select operation:"
echo "1. Addition"
echo "2. Subtraction"
echo "3. Multiplication"
echo "4. Division"
read choice

case $choice in
1) result=$((a + b))
   echo "Result = $result"
   ;;
2) result=$((a - b))
   echo "Result = $result"
   ;;
3) result=$((a * b))
   echo "Result = $result"
   ;;
4) 
   # Using 'bc' to handle decimals (scale=2 means 2 decimal places)
   # We also added a quick check to prevent dividing by zero!
   if [ "$b" -eq 0 ]; then
       echo "Error: Cannot divide by zero!"
   else
       result=$(echo "scale=2; $a / $b" | bc)
       echo "Result = $result"
   fi
   ;;
*) echo "Invalid choice"
   ;;
esac
