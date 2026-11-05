### Dependencies

+ [doctest](https://github.com/doctest/doctest)

### Notes

+ No check is performed whether contents of CNPs or even their sizes are representable as int types.


### Summary

**CNTP (Shamir et al., CPM 2016)**
- **Class:** polynomial; solvable in linear time.
- **Best algorithm:** Alg2, O(n) time and O(1) space. It is a refinement of a pseudo-polynomial DP, Alg1 at O(nN²) time and O(N) space. Backtracking to recover the actual transformation takes O(n) space.
- **Proofs:** correctness is proved (Prop. 2, Lemmas 13 and 15, Theorems 14 and 16). There is no hardness result because none is needed. Several proofs (Props. 5, 7, 10 and the case analysis) are omitted or only sketched in the text provided.

**CN3 (El-Kebir et al.)**
- **Class:** unknown. The paper says its complexity "remains an open problem," so there is no NP-hardness proof and no polynomial-time algorithm.
- **Best algorithm:** DP-Alg2 at O(nN⁷) time and O(nN⁴) space. This is pseudo-polynomial and linear in n. There is also an ILP with O(n) variables and constraints, which was faster than the DP in their experiments except at N = 2.
- **Proofs:** correctness is proved for the DP and the ILP (Lemmas 4 and 8, Theorem 2, with the DP-Alg2 speedup in Appendix B). The ILP's integrality is partly relaxed (Lemma 9), but the paper only hypothesizes that the LP relaxation is half-integral.

**CNT (El-Kebir et al.)**
- **Class:** NP-hard (Theorem 1). The paper doesn't state membership in NP.
- **Best algorithm:** an ILP with O(k²n + kn log e) variables and constraints. It has no polynomial guarantee. In experiments, 302 of 324 instances were solved to optimality within 5 hours, with the unsolved ones all at k = 8.
- **Proofs:** hardness is by reduction from the Maximum Parsimony Phylogeny problem (Foulds and Graham, NP-complete). The reduction uses "wall" gadgets to confine each event to one position. The proof is in the appendix. The ILP's correctness is argued only in outline, and the full formulation is in Appendix D.