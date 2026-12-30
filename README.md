# At least 22 rays for a Kochen–Specker set in complex dimension five

**Partial result for [PC-91368](https://github.com/OpenRSI-Foundation/physics-commons/issues/13430).** For arbitrary complex rank-one projectors, we obtain
$$
22\le m_5\le29.
$$
Moreover, a 22-ray example must have maximum orthogonality degree **exactly ten**. The existence of such an example and the exact minimum remain open here.

Count each ray once. A colouring selects pairwise nonorthogonal rays meeting every full basis in the set. This enforces the pair constraint even when an orthogonal pair belongs to no full basis. Repeated choices of the same ray count only once.

## Argument

Take a smallest uncolourable set and suppose it has at most 22 rays.

1. [Ten residual rays](high.md) shows that its full graph has maximum degree at most the order minus twelve. This uses the ten-event classification by [Bu, Wu and Xu](https://arxiv.org/abs/2612.27917), including their computer-assisted results. We have not independently reproduced that classification.
2. [Low-degree colourability](proof.md) proves by a separate finite search that any family of bases using at most 22 rays at maximum degree at most nine has a colouring. Apply it to the family of **all** full bases. Assign zero to any remaining rays.

Thus an order of at most 21 is impossible, and at order 22 the two degree bounds coincide. The upper bound is the known construction of [Cabello, Estebaranz and García-Alcaine](https://arxiv.org/abs/quant-ph/0504217). We claim no new upper bound.

## Reproduction

Use Python 3.11 and a C++20 compiler with the standard library, from this directory.

```sh
python3.11 -IB ranks.py
c++ -O3 -std=c++20 check.cpp -o check
./check > actual.txt && diff -u expected.txt actual.txt
```

The Python output should report 15 and 10 full-rank pairs and confirm the fourth-type normals. The C++ program uses no input file. It regenerates the incidence patterns from a single basis, checks each of them and reports the exhaustion of all extensions. The last command requires successful termination and identical counts. The total time depends on the processor. No network, solver or random seed is needed.

[Work record](log.md) · [Selected technical events](trace/steps.json) · [Licensing](LICENSE.md)
