# Scripts_Private_MC

Scripts to run private MC production.

## Analysis of the NanoGen data

`firstAna_nanogen_weight_lastCopy.C` analyses the NanoGen data. This is an initial version and uses as an input only one root file. The user has to keep attention on the coupling `gzp` used at generation level. The script produces initial histograms that are used for further analysis. 
### Usage
Run the script with:
```bash
root -l firstAna_nanogen_weight_lastCopy.C
```

`ana_nanogen_reweight_v1.cc` analyses the NanoGen data, generated with different weights with respect to the coupling `gzp`. The script produces initial histograms that are used for further analysis. It can read from several input files related to the same sample.
### Usage
Run the script with:
```bash
root -l -q ana_nanogen_reweight_v1.cc+
```

