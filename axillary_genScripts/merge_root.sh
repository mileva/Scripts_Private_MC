#!/bin/bash

for (( i=1; i<=15; i++ )); do
    start=$(( (i - 1) * 10 ))
    end=$(( start + 9 ))
    
    input_files=()
    for (( j=start; j<=end; j++ )); do
        file="dirlhegs_${j}/LHEGS_nanogen_${j}.root"
        if [[ -f "$file" ]]; then
            input_files+=("$file")
        else
            echo "the file $file is missing!"
        fi
    done

    output_file="LHEGS_nanogen_Merged${i}.root"
    
    echo "Merging $output_file of indeces $start to $end..."
    hadd -f "$output_file" "${input_files[@]}"
done

echo "Ready with all output files"

