# Low-degree colourability in dimension five

**Proposition.** Suppose a family of orthonormal bases in $\mathbb C^5$ uses at most 22 distinct rays, each orthogonal to at most nine of the others. Then some set of pairwise nonorthogonal rays meets every basis in the family.

We give a finite proof using [check.cpp](check.cpp). The orthogonality graph may have arbitrary extra edges subject to the geometric necessities used below. In particular we do not discard orthogonality outside bases. All calculations in the search are discrete.

## Two tools for finishing a selection

First, if two nonorthogonal representatives $x,y$ have been chosen and a single basis remains, that basis has some member not orthogonal to either. Otherwise expansion in it gives $\langle x,y\rangle=0$.

Second, an arbitrary unit ray representative $x$ can be extended to hit **three** further bases. Repeated bases and repeated choices are allowed here. In each basis keep just the vectors having nonzero inner product with $x$. Write $P,Q,R$ for the orthogonal projections onto the respective retained spans. All three fix $x$.

On the whole space we have
$$
(Q+R-I/2)^2=QR+RQ+I/4\succeq 0.
$$
Compute $\operatorname{Re}\operatorname{tr}(PQR)$ using an orthonormal basis of the range of $P$ starting with $x$, extended to the full space. The contribution at $x$ is one, each of at most four further range vectors contributes at least $-1/8$ by the displayed identity, and the other terms are zero. Thus the real part is at least $1/2$. Expanding the projections as sums over the retained vectors yields a nonzero term
$$
\langle p,q\rangle \langle q,r\rangle \langle r,p\rangle .
$$
The corresponding three choices work together with $x$. This also handles one or two further bases by repetition. Identification of repeated rays causes no problem. Pairwise nonorthogonality ensures that a basis cannot be hit twice by distinct rays.

## Necessary conditions on partial graphs

Store a graph of **required** orthogonalities, starting with all pairs in each basis. For a ray $i$ and a basis $B$, its possible support is $B$ minus its current graph neighbours. The actual support in $B$ is a subset of this set. Apply the following rules until stable, rejecting a loop or degree above nine.

* An outside ray needs at least two possible coordinates. With one or fewer it would be zero or an existing basis ray.
* Disjoint possible supports imply orthogonality.
* Suppose an outside ray has just two possible coordinates and is already required to be orthogonal to another ray. If their possible supports meet in one coordinate, the other ray must vanish there. Indeed the outside ray uses both coordinates, and a single nonzero term cannot cancel. Insert the corresponding orthogonality edge.

These are the rules of the function **force**. It suffices to start the disjoint-support test from an outside ray. Both rays in the basis are already covered. The tests can be weaker than full geometric realisability.

An additional rejection at a terminal node uses a dimension count. If a distinct set of rays $S$ spans at most a plane, every two of them span it when $|S|\ge 2$. A vertex adjacent to two of them must be adjacent to every member of $S$. This is impossible if the vertex is itself in $S$, or if adjoining all those neighbours exceeds degree nine. In either case the set must span at least three dimensions. For a triple and its common neighbours the spans are perpendicular. If both require at least three dimensions we reject the graph. See **needs_three** and **impossible**.

## Generating incidence patterns

We may discard rays in no chosen basis and eventually set them to zero. The empty family is trivial. Start with one basis. At each level keep one representative per incidence type. Grow each by a further basis as follows.

1. Partition the old labels according to the bases containing them. A permutation within a class preserves the family. For each class choose a count from zero up to the class size, subject to a total of at most five, using the first labels of that class. Fill all remaining slots with fresh labels. This covers every extension up to relabelling.
2. Enforce the ray limit. Reject four or more old labels from a single basis, since four orthogonal rays have a unique completing ray. Also reject an old chosen ray if the union of its previously required neighbours and the currently chosen labels already contains more than ten labels, including itself. Neither failure can be repaired by adding more labels.
3. Insert all edges of the new basis and apply the necessary conditions in **force**. Keep the resulting family up to relabelling. The edge information can be recomputed from its bases.

For the type key, start with a single ordered class of 22 columns, padding the incidence matrix with unused labels. Encode a row by the counts it selects in the current ordered classes. Split every class into the selected and unselected parts, in that order, omitting empty parts. Repeat with the next row. With the fixed initial size this string determines the matrix up to column permutations, since all class sizes and splits can be recovered. Counts are individual digits from zero to five and rows are delimited. Function **key** takes the lexicographically largest such string over all row orders, considering all ties for the largest current row. Thus key equality is safe for merging.

Inductively every realisable family in the stated range is represented. Each of its subfamilies is admissible, its next basis can be added after a relabelling, and all pruning rules are necessary. We extend **even those families already proved colourable**. When the next level is empty no larger family is possible.
## Testing all completions of one incidence pattern

The function **plans** lists masks of rays. A mask is a witness if all its pairs turn out to be nonorthogonal. It must hit every listed basis, or leave at most three bases after selecting one ray, or leave just one basis after selecting two rays. The two lemmas above justify these last alternatives. During generation each new ray avoids bases already hit, and avoids known conflicts. Stopping at an early witness is safe. Missing a possible witness would hurt the search, but could not certify a false result.

The recursive function **check** keeps required and forbidden edges. Its goal is to rule out any uncolourable realisation extending these decisions. It first propagates required edges and rejects contradictions. For each witness still free of required internal edges it lists the pairs that could still spoil it. These have both endpoints below the degree limit and are not forbidden. If the list is empty, the witness works in every completion at this node.

Otherwise take one such list. In any counterexample at least one of its pairs must become an edge. Branch on the first such pair, requiring it and forbidding all earlier pairs in that list. Each child has strictly more required edges. If no witness remains free of conflicts, apply the perpendicular-span test above. Unless that succeeds, the function reports an unresolved case and the program exits unsuccessfully. Neither a timeout nor a failed search for a witness counts as an exclusion.

The full counts are in [expected.txt](expected.txt). There are 62,632 nonempty incidence types passing the generation filters, with between one and twelve bases, and no next level. They include types that need not be realisable. The recursive tests visit 11,597,176 nodes, inclusive of roots and rejections. Every call at the root succeeds. This proves the proposition.
