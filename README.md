# Scripts_Private_MC

Scripts to run private MC production.

## Event generation


### MG5 cards preparation

The MG5 cards are kept in the directory `mg5Cards`. 
The subdirectory `zprimeTo2Tau_M250_2j_LO_rew` contains cards with the signal Zp production and mass 250 GeV and up to 2 additional jets. This particular generation explores the re-weightening procedure, in order to take into account 7 different gzp coupling parameters. The original coupling is set to gzp=1.5, while the rest are taken into account in the reweight_card.dat. The cards are used gor gridpack generation, though they might be used for standalone MG5 generation, as well.

Cards with no reweightening:
Signal events without re-weight - `zprimeTo2Tau_M250_2j_LO`
Signal + DY + interference (S & DY) - `zprimeTo2Tau_M250_inter_2j_LO`
Only DY - `zprimeTo2Tau_M250_sm_2j_LO`

All the cards are LO.
In all the cases before generatin start, check the cards and their content. Keept into account the parameters's changes in the parameter card or for instance the bwcutoff, mmll and mmllmax parameters are the once, you need!!

### Gridpack generation

The gridpack generation follows the recommendation of the CMS-Gen group.

### NanoGen event generation, hadronizatoin and decays

Every gridpack is generated for 10000 events. The gridpack is passed to Pythia8, exploring the CMS standard sequence for a MC data production, and the output is configured to be NanoGen (for initial physics studies). No detector simulation is performed on this step. It is adjusted to be compatible with the `RunIII2024Summer24` campaign conditions, and explores CMSSW_14_0_21_patch4 and thus requires a singularity container `cmssw-el8`. For other MC campaigns it must be changed. In order to get higher statistics a set of parallel runs with random seeds are submitted. The recipe is as follows:

#### CMSSW related setup:

```bash
cmssw-el8
cmsrel CMSSW_14_0_21_patch4
cd CMSSW_14_0_21_patch4/src
cmsenv
```
#### Working directory setup and job submission

Prepare an axillary directory, for instance:

```bash
mkdir M250S
cd M250S
```

Copy the files `axillary_genScripts/runLHEGS_nanoGen.py` and `axillary_genScripts/mySubmit.sh`. Edit the file `runLHEGS_nanoGen.py` and configure the name of the input gridpack. Once it is ready, submit `mySubmit.sh`. In order to be able to detach from the session, submit it with the command:

```bash
nohup bash mySubmit.sh > mySubmit.log 2>&1 < /dev/null &
```

This will submit 150 jobs with 10000 events with uniq run, section and event number. For every job a subdirctory `dirlhegs_*` will be created. You may check how is going with the running cmsRun jobs exploring for instance the following command:

```bash
ps -ef | grep cmsRun
```

### Collecting the cross section information and merging the output files (optional).

Once the cmsRun jobs are ready in every subdirectory the output root and log files are storred. The root file is NanoGen format. The end of the log file contains an infromation about the cross section, calculated with [GenXsecAnalyzer](https://cms-generators.docs.cern.ch/useful-tools-and-links/HowToGenXSecAnalyzer/), calculated for every 10000 events. In order to collect this information in one place, explore the following command:

```bash
grep -h -m 1 -A 20 '^GenXsecAnalyzer:' dirlhe*/*.log > output.txt
```
In order to calculate the final cross section for the entire generated sample, explore `axillary_genScripts/xsec_lumi.awk` with the command:

```bash
awk -f xsec_lumi.awk output.txt | tee sim_summary.txt
```

This will collect the cross section information that will be needed for a comparison with other samples.

It might be needed to merge the output files in order to get a reduced number of files with larger size. For this use `axillary_genScripts/merge_root.sh`:

```bash
chmod +x merge_root.sh
./merge_root.sh
```
Once it is done, you are ready to analyze your data. Similar approach might be used in a standalone MG+Pythia+Delphes simulation. (To be added later)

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

