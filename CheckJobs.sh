#!/bin/bash

nfiles=1499
jobname="8390D1E63F1B4A51B81D77B9AC26BD49"

mkdir -p CheckMissing
cd CheckMissing
rm -f missing.log   # Použij -f pro bezpečné odstranění
touch missing.log
cd ..

failed=()
for (( i = 0; i < nfiles; i++ )); do
    if [ ! -e "production/MC_2014_mid_${i}_jets.root" ]; then
        failed+=(${i})  # Moderní zápis pro přidání do pole
    fi
done

echo "Jobs with missing output: ${#failed[@]}"
size=${#failed[@]}

cd CheckMissing
if [ ${size} -eq 0 ]; then
    echo "No missing .root files!"
    exit 0
fi

for (( i = 0; i < size-1; i++ )); do
    printf "%d," ${failed[i]} >> missing.log
done
printf "%d" ${failed[size-1]} >> missing.log  # Poslední číslo bez čárky

cat missing.log
echo

# Vytvoření seznamu čísel pro resubmit
resubmit_jobs=$(printf "%s," "${failed[@]}")
resubmit_jobs=${resubmit_jobs%,}  # Odstraní poslední čárku

cd ..

# Resubmit pomocí star-submit
echo "Resubmitting jobs: ${resubmit_jobs}"
star-submit -r ${resubmit_jobs} HIOverlay${jobname}.session.xml
echo "Resubmission complete."
