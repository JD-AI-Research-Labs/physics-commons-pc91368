# The case of ten residual rays

Write $n$ for the number of rays, $G$ for their **full** orthogonality graph and $\Delta$ for its maximum degree. A colouring here selects an independent set meeting every orthonormal basis drawn from the rays.

**Claim.** A vertex-minimal uncolourable set in complex dimension five with $n\le22$ satisfies $\Delta\le n-12$. This section uses the ten-event classification of Bu, Wu and Xu. The argument after that input is specific to dimension five.

## Reduction and external input

Every ray in a vertex-minimal example belongs to a basis. Otherwise one could extend a colouring after its deletion by giving it value zero. Let $v$ be a ray of degree $\Delta$, let $N$ be its open neighbourhood and put $R=S\setminus(N\cup\{v\})$.

Try selecting $v$. Bases not containing it give contexts on $R$ by retaining just their members in $R$. Each such context spans $v$, by expanding $v$ in that basis. Each retained ray has nonzero probability in state $v$. An independent set in $R$ meeting every such context would extend to a colouring, so these contexts with the full graph on $R$ give a GHZ contradiction.

We use the following results from [Bu, Wu and Xu, arXiv:2612.27917v1](https://arxiv.org/pdf/2612.27917v1), Lemmas 1 and 4, Proposition 1, Appendix A.2 (including Table A1), and the reduction in Appendix D.

* At least ten event rays are required.
* At equality, take an inclusion-minimal uncolourable subfamily of the inherited contexts, keeping all orthogonal pairs. Every event is needed by minimal order. The faithful possibilities are $H_3,H_4,H_5$. The last requires dimension six. The other two span dimension four and are fixed up to unitary equivalence by the Gram matrices there. The labels below follow Table A1, with A denoting ten.

We rely on these results, including the computer-assisted classification. We do not rerun it. If $|R|>10$ the claim already follows. Assume equality, so $\Delta=n-11\le11$. Write $W=\operatorname{span}R$ and $U=W^\perp$, a line.

A triple in the selected subfamily must have two completion rays in $N$ to give its original basis. No such completion ray can be $U$. It would be orthogonal to the ten residual rays, $v$ and its partner, giving degree at least twelve. In particular two triples spanning $W$ together cannot share a completion ray.

## Six pairs for the third type

For $H_3$ take the six triples 157, 149, 379, 25A, 36A, 48A. Any two span $W$. One quick check uses the columns of $A_3$ in (A9), since applying $D_3$ preserves the ranks. The six kernels of the transposed triple matrices are distinct lines, as checked by the accompanying [integer calculation](ranks.py). Thus the triples require twelve distinct elements of $N$, which is impossible.

## Five planes for the fourth type

Use (A10) for $H_4$ and identify $W$ with $\mathbb C^4$ in those coordinates. The common scaling does not matter. For the indicated triples, normal vectors within $W$ are

| $i$ | triple | $q_i$ |
|---|---|---|
| 1 | 157 | $(0,0,-1,1)$ |
| 2 | 149 | $(0,-1,1,0)$ |
| 3 | 379 | $(-1,0,1,0)$ |
| 4 | 36A | $(0,-1,0,1)$ |
| 5 | 48A | $(-1,0,0,1)$ |

These normals are pairwise nonproportional, so ten distinct neighbours are required. The two completion rays for triple $i$ form an orthogonal basis of $U\oplus\mathbb C q_i$. Each has both components nonzero, since a pure $q_i$ would require partner $U$.

A basis through $v$ needs four mutually orthogonal members of $N$. It cannot use both members of one of these pairs together with any member of another pair, since every member has nonzero projection on $U$. Also $q_2\perp q_5$ and $q_3\perp q_4$. For each of these two combinations, members of the corresponding pairs have nonzero inner product coming solely from the common line $U$. Among the ten neighbours one can therefore take at most three mutually orthogonal rays. This excludes $\Delta=10$.

If $\Delta=11$, denote the remaining neighbour by $z$. The context 25 of $H_4$ needs three completion rays. Its two rays are proportional to $(1,1,0,0)$ and $(0,0,1,1)$. Of the ten specified neighbours only the first pair is orthogonal to both. Hence 25 must be completed by that pair and $z$. Orthogonality to the first pair puts $z$ in $W$ perpendicular to $q_1$. Orthogonality also to 2 and 5 gives $z=\mathbb C(1,-1,0,0)$. This line is nonorthogonal to every member of pairs two through five. It can therefore occur with at most two of the ten neighbours in a mutually orthogonal family. Again there is no basis through $v$. This finishes the claim.
