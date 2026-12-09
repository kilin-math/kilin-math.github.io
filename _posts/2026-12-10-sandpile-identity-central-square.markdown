---
categories: mathematics
date: "2026-12-09 18:00:00 +0800"
layout: post 
title: "The central square of the sandpile
identity (and an arXiv rejection)" 
---

Here is a well known problem about the Abelian sandpile.
Take a large square of the integer lattice, with grains
disappearing at its boundary. Whenever a vertex has at least
four grains, it sends one grain to each of its four
neighbors. The recurrent stable configurations form a finite
Abelian group under addition followed by stabilization. Its
identity element is not the empty configuration: it is a
remarkably intricate fractal pattern. Yet in the middle of
this pattern there is a large square in which every vertex
has exactly two grains. How large is this square?

![image](/assets/pics/1000.png){: style="float: center;
width: 30em"}


Let $b_m$ be the half-side of the largest such concentric
square in the identity on a $2m\times 2m$ lattice square. In
2015, [Andrea
Sportiello](https://app.icerm.brown.edu/materials/Abstracts/
sp-s15-w3/The_limit_shape_of_the_Abelian_Sandpile_identity_%
5D_Andrea_Sportiello%2C_Universit%C3%A9_de_Paris_XIII_%
28Paris-Nord%29%2C_CNRS_and_LIPN.pdf) announced the value of
its limiting relative size. A few days ago, [Robin
Kaiser](https://arxiv.org/abs/2612.11003) proved that the
central square has positive macroscopic size.

In a new manuscript, [*The limiting central square of the
sandpile
identity*](/assets/sandpile_central_square_simplified.pdf),
I proved the exactness for Sportiello's value:

$ \boxed{\displaystyle
\lim_{m\to\infty}\frac{b_m}{m}=1-d=0.4168436263\ldots,\qquad
d(d+\tfrac12)(d+1)=1.} $

## The idea of the proof

The starting point is the continuum theory of [Pegden and
Smart](https://arxiv.org/abs/1105.0111) and the remarkable
[Apollonian classification of integer superharmonic
matrices](https://arxiv.org/abs/1309.3267) by Levine, Pegden
and Smart. Instead of studying the configuration directly,
we construct its limiting potential by applying two affine
transformations to its gradient graph. On the associated
Hessian circles, these transformations act as $s\mapsto s+i$
and $s\mapsto s/(1-is)$. The resulting recursive pieces fit
together precisely when the parameter $d$ satisfies the
cubic equation above. The remaining region is filled using
an [Apollonian
triangulation](https://arxiv.org/abs/1208.4839). Finally,
Kaiser's discrete rigidity estimate is used to rule out
individual defects that might be invisible in the continuum
limit. This last step is essential: a limiting density of
two does not by itself imply that every lattice vertex has
exactly two grains.

## An arXiv rejection

The project was developed over the past few months with
extensive assistance from ChatGPT and OpenAI Codex, through
numerous mathematical discussions, computational
experiments, and attempts at constructing the continuum
potential.

However, Robin Kaiser's argument provided the essential
missing ingredient: the passage from the continuum limit to
an exact square of height two in the discrete configuration.
Without his result, I had been unable to complete the proof.
Once Kaiser's paper appeared, it took just one day to put
the pieces together and finish the manuscript.

I submitted the paper to arXiv, but it was rejected by the
moderators. The message says that the submission "would
benefit from additional review and revision" and that it can
be reconsidered via appeal if published in a conventional
journal. Even publication would not guarantee acceptance by
arXiv. It did not say that the use of AI was the reason for
the rejection.

I find this situation rather amusing. The manuscript could
certainly be improved (or perhaps what is really needed is a
comprehensive book on the subject?). Nor do I care
particularly about priority here: the final step consists
largely of putting together several beautiful results by
other mathematicians, with substantial help from AI.

So, in a sense, I am perfectly fine with the outcome. Still,
I think a little bit of noise might be useful in drawing
attention to this nice and visual subject.



![image](/assets/pics/arxiv.png){: style="float: center;
width: 30em"}




