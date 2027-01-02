# Usage: awk -f xsec_lumi.awk output.txt | tee sim_summary.txt

function commit() {
    if (have_xs && have_n) {
        w = 1 / (ds * ds)
        sumW += w; sumWS += s * w; sumWS2 += s * s * w
        Ntot += n; Nneg += nneg; njobs++
    } else if (inblock) {
        nbad++                       # a block without valid cross section (for instnace "not available")
    }
    have_xs = have_n = 0; inblock = 0
}

/^GenXsecAnalyzer:/ { commit(); inblock = 1; next }

# a row "Total  xsec +/- err  passed nposw nnegw tried ..."
/^Total[ \t]/ { n = $5; nneg = $7; have_n = 1 }

# final cross section, after the filter
/^After filter: final cross section =/ {
    for (i = 1; i <= NF; i++)
        if ($i == "=") { s = $(i+1); ds = $(i+3); break }
    if (ds > 0) have_xs = 1
}

END {
    commit()
    if (njobs == 0) { print "No valid blocks found"; exit 1 }

    sig  = sumWS / sumW                       # σ_comb
    dsig = 1 / sqrt(sumW)                     # Δσ_comb
    chi2 = sumWS2 - sumWS * sumWS / sumW      # Σ w (σ_i - σ_comb)^2
    ndf  = njobs - 1

    lumi_pb  = Ntot / sig                     # pb^-1
    dlumi_pb = lumi_pb * dsig / sig           # from σ uncertainties only
    printf "Valid jobs (N)         = %d\n", njobs
    printf "Skipped blocks         = %d\n", nbad
    printf "Total events (passed)  = %d\n", Ntot
    printf "Negative-weight events = %d\n", Nneg
    printf "sigma_comb             = %.6g pb\n", sig
    printf "dsigma_comb            = %.3g pb  (%.3f %%)\n", dsig, 100 * dsig / sig
    if (ndf > 0) printf "chi2/ndf               = %.2f / %d = %.2f\n", chi2, ndf, chi2 / ndf
    printf "Simulated lumi         = %.6g +- %.2g pb^-1\n", lumi_pb, dlumi_pb
    printf "Simulated lumi         = %.6g +- %.2g fb^-1\n", lumi_pb / 1000, dlumi_pb / 1000
}

#{ echo "# $(date '+%F %T')  input: head -80 output.txt"; awk -f xsec_lumi.awk output.txt; } | tee sim_summary.txt
