---
layout: page
title: Sandpile identity
permalink: /sandpile-identity/
description: Explore the Abelian sandpile identity on a 59,049 × 59,049 square, down to the number of grains at each site.
---

This is the identity of the Abelian sandpile group on a **59,049 × 59,049** square with a wired boundary. The side length is 3<sup>10</sup>. Zoom into the pale center to find a cross just one site wide.

<style>
#sandpile-figure { margin: 1.25em 0; }
#sandpile-figure [hidden] { display: none; }
#sandpile-figure .tools { display: flex; flex-wrap: wrap; align-items: center; gap: .6em 1.15em; margin-bottom: .85em; }
#sandpile-figure .tools a { font-size: .96em; }
#sandpile-figure .tools .start { color: #fff; background: #18687a; padding: .62em 1.05em; font-weight: 500; border-radius: 5px; }
#sandpile-figure .start:hover { background: #125565; text-decoration: none; }
#sandpile-preview { display: block; cursor: zoom-in; }
#sandpile-preview img { width: 100%; height: auto; display: block; }
#sandpile-view { width: 100%; height: clamp(510px, 82vh, 880px); border: 1px solid #d5ddda; box-sizing: border-box; display: block; }
#sandpile-figure figcaption { margin-top: .75em; color: #485359; }
#sandpile-figure .key { display: inline-flex; gap: .85em; align-items: center; margin-right: .4em; }
#sandpile-figure .key span { display: inline-flex; align-items: center; gap: .26em; }
#sandpile-figure .key i { width: .9em; height: .9em; border-radius: 2px; }
.sp-eq { text-align: center; font: 1.18em/1.6 Georgia, serif; margin: 1em auto; }
.sp-nine { width: auto; margin: 1em auto; border: 0; }
.sp-nine td { text-align: center; width: 2.2em; height: 2.2em; padding: 0; border: 2px solid white; color: #1a2137; background: #e4d7b6; font-weight: 600; }
.sp-nine tr:nth-child(2) td, .sp-nine td:nth-child(2) { background: #78658f; color: white; }
.sp-nine tr:nth-child(2) td:nth-child(2) { background: #1a2137; }
.sp-detail { margin: 1em 0; border-block: 1px solid #d5ddda; }
.sp-detail summary { color: #18687a; cursor: pointer; font-weight: 500; padding: .8em 0; }
#sandpile-figure, .post-content :is(h2,h3) { scroll-margin-top: 1em; }
.post-content h2 { margin-top: 1.4em; line-height: 1.25; }
.post-content h3 { margin-top: 1.15em; line-height: 1.35; }
.post-content pre { overflow-x: auto; }
</style>

<figure id="sandpile-figure">
  <div class="tools">
    <a class="start" href="viewer/" aria-controls="sandpile-view" aria-expanded="false">Explore the square</a>
    <a href="viewer/" target="_blank" rel="noopener">Open in a new tab ↗</a>
    <a href="overview.png">Overview (PNG)</a>
    <a href="#story">Story &amp; definition</a>
    <a href="#algorithm">Algorithm</a>
    <a href="#code">Code</a>
  </div>
  <a id="sandpile-preview" href="viewer/" aria-label="Zoom into the sandpile identity">
    <img src="identity-59049.png" alt="A pale central square surrounded by repeating patterns of curved triangles in the sandpile identity" width="729" height="729" />
  </a>
  <iframe id="sandpile-view" title="Interactive sandpile identity on a 59,049 by 59,049 square" hidden></iframe>
  <figcaption>
    <span id="sandpile-static-key">Grains per site&nbsp;
      <span class="key">
        <span><i style="background:#1a2137"></i>0</span>
        <span><i style="background:#78658f"></i>1</span>
        <span><i style="background:#e4d7b6"></i>2</span>
        <span><i style="background:#357e8d"></i>3</span>
      </span>
      The overview averages the colors of nearby sites.
    </span>
    <span id="sandpile-help" hidden>Scroll or pinch to zoom and drag to move. Choose <strong>1:1</strong> to see one pixel per site. The origin is at the center, with positive <em>y</em> pointing up.</span>
  </figcaption>
  <div class="tools" style="margin-top:.65em">
    <a href="viewer/#center">See the central cross</a>
    <a href="viewer/#edge">Find the edge of the pale square</a>
  </div>
</figure>

<script>
(function () {
  const figure = document.getElementById('sandpile-figure');
  const toggle = figure.querySelector('.start');
  const preview = document.getElementById('sandpile-preview');
  const viewer = document.getElementById('sandpile-view');
  function changeView(event) {
    if (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey || event.button) return;
    event.preventDefault();
    const open = viewer.hidden;
    preview.hidden = open;
    viewer.hidden = !open;
    document.getElementById('sandpile-static-key').hidden = open;
    document.getElementById('sandpile-help').hidden = !open;
    toggle.textContent = open ? 'Show the picture' : 'Explore the square';
    toggle.setAttribute('aria-expanded', String(open));
    if (open && !viewer.hasAttribute('src')) viewer.src = toggle.href;
    figure.scrollIntoView({block: 'nearest'});
  }
  toggle.addEventListener('click', changeView);
  preview.addEventListener('click', changeView);
})();
</script>

## How can eight billion grains add up to zero?
{: #story}

Pick any recurrent sandpile on this square. Add the entire picture to it, site by site, and let the grains tumble. Every site will end up with exactly as many grains as it had before. The picture contains **8,122,414,608 grains**, yet it acts as zero.

[The definition](#definition) · [The central square](#cross) · [The heuristic](#heuristic) · [The algorithm](#algorithm) · [Code and data](#code)

The story began with avalanches. In 1987, [Per Bak, Chao Tang and Kurt Wiesenfeld](https://doi.org/10.1103/PhysRevLett.59.381) studied how a slowly driven system could produce events on many scales. One extra grain might do almost nothing, or it might set off a cascade across the box.

In 1990, [Deepak Dhar](https://doi.org/10.1103/PhysRevLett.64.1613) showed how much algebra lies behind these avalanches. Adding grains at two different sites gives the same final state in either order. On the states that recur, the addition operators form an Abelian group. In 1991, [Michael Creutz](https://doi.org/10.1063/1.168408) studied the identity as a configuration in its own right. The question then becomes geometric. Why should the neutral element have such a complicated shape?

## The definition
{: #definition}

Put a nonnegative integer number of grains at each site of a square grid. A site with at least four grains may **topple**. It loses four and sends one to each of its four nearest neighbors. Every step outside the square leads to the same sink, where grains disappear. This is the wired boundary. A corner loses two grains to the sink each time it topples.

Continue until every height is 0, 1, 2 or 3. The process terminates, and the final configuration is independent of the order of legal topplings. Write <i>S</i>(<i>a</i>) for this **stabilization**.

A stable configuration is **recurrent** if it can be reached from every stable configuration by adding grains and stabilizing. On these configurations, addition is <i>a</i> ⊕ <i>b</i> = <i>S</i>(<i>a</i> + <i>b</i>). The **identity** is the unique recurrent configuration <i>e</i> satisfying

<p class="sp-eq"><i>S</i>(<i>a</i> + <i>e</i>) = <i>a</i> &nbsp; for every recurrent <i>a</i>.</p>

Why doesn’t the empty square qualify? It leaves every pile unchanged, but it is transient. Starting with grains on a square of side at least two, a final toppling would always leave at least one grain on a neighbor inside the box. So we could never get back to the empty square.

### Try it on nine sites

The first square in the computation has side 3. Here is its entire identity.

<table class="sp-nine" aria-label="Identity on a three by three square">
  <tbody>
    <tr><td>2</td><td>1</td><td>2</td></tr>
    <tr><td>1</td><td>0</td><td>1</td></tr>
    <tr><td>2</td><td>1</td><td>2</td></tr>
  </tbody>
</table>

Add it to itself. Each corner now has four grains. Topple the four corners, then the four edge midpoints, then the center. Every site has toppled once, and the original picture is back. On this tiny grid the identity happens to be exactly the number of edges from each site to the sink. On the large grid, the very same nine numbers appear if you [zoom into the center](viewer/#center).

## Where does the pale square end?
{: #cross}

In the picture above, the pale region looks uniformly filled with twos. At full resolution a cross appears. Along either axis the height drops to one, and where the two axes meet it drops to zero. The viewer puts the origin at that intersection.

Follow the horizontal axis to the right. At <i>x</i> = 12,307 there is still one grain. At <i>x</i> = 12,308 there are two. [Look at the transition](viewer/#edge) and move one site up. There the corresponding heights are two and three. Checking every site gives a largest centered square with this pattern of side **2 × 12,307 + 1 = 24,615**.

For an **even** side length the center lies between four sites. The analogous question asks for a square filled entirely with twos. In 2015 [Andrea Sportiello](https://app.icerm.brown.edu/materials/Abstracts/sp-s15-w3/The_limit_shape_of_the_Abelian_Sandpile_identity_%5D_Andrea_Sportiello%2C_Universit%C3%A9_de_Paris_XIII_%28Paris-Nord%29%2C_CNRS_and_LIPN.pdf) announced a remarkably simple prediction for its limiting fraction of the side length. Take the positive root <i>d</i> of

<p class="sp-eq"><i>d</i>(<i>d</i> + ½)(<i>d</i> + 1) = 1.</p>

The fraction is 1 − <i>d</i> ≈ 0.4168436263. [Robin Kaiser](https://arxiv.org/abs/2612.11003) proved that the central square occupies a positive fraction of the side. The [companion article]({% post_url 2026-12-10-sandpile-identity-central-square %}) and [manuscript](/assets/sandpile_central_square_simplified.pdf) explain the formula for the even case.

What happens if we try that fraction here? Multiplying by 59,049 gives 24,614.20, less than one site away from the observed 24,615. This is a comparison with **one odd square**. The even-side limit alone gives neither this rounding accuracy nor the one-site cross.

## A heuristic for the shape
{: #heuristic}

The colors change abruptly from site to site. A smoother quantity to predict is an integer function <i>q</i>, called the potential. Set it to zero outside the box. Write <i>L</i> for the positive wired Laplacian, so the proposed height at a site <i>v</i> is

<p class="sp-eq"><i>h</i>(<i>v</i>) = <i>Lq</i>(<i>v</i>) = 4<i>q</i>(<i>v</i>) − ∑<sub><i>w</i> ∼ <i>v</i></sub> <i>q</i>(<i>w</i>).</p>

This sign convention makes a toppling at <i>v</i> particularly simple. Decrease <i>q</i>(<i>v</i>) by one. The formula subtracts four from its height and adds one at each neighbor inside the box.

Here is a local model for the cross. Put <i>T</i>(<i>t</i>) = &#124;<i>t</i>&#124;(&#124;<i>t</i>&#124; − 1)/2 and try

<p class="sp-eq"><i>q</i>(<i>x</i>, <i>y</i>) = <i>C</i> − <i>T</i>(<i>x</i>) − <i>T</i>(<i>y</i>).</p>

The second difference of <i>T</i> is one away from zero. At zero its three consecutive values are 0, 0, 0, so the second difference vanishes. Thus each nonzero coordinate contributes one grain. This explains how a single quadratic profile on each quadrant can produce the three heights at the center. Determining how far that profile extends requires information from the rest of the square.

The potential also suggests how to enlarge an image. Tripling distances divides second differences of a smooth profile by roughly nine. Multiply the potential by nine to compensate. Fine details of the heights may change completely even when this prediction for the potential is close. [Eavan’s account of large identities](https://eavan.blog/posts/big-identity-sandpiles.html) describes a related approach using a Poisson solve. The program here extrapolates the potentials of two smaller identities directly.

## How the computation works
{: #algorithm}

### 1. Stay in the zero class

Two configurations are equivalent if their difference is <i>Lz</i> for some integer-valued <i>z</i> vanishing outside the square. A toppling preserves this class. The [sandpile group theorem](https://lionellevine.github.io/sand.pdf) gives exactly one recurrent configuration per class. Adding a pile in the zero class to a recurrent pile preserves its class, so after stabilization we get the same recurrent pile back. This is the reason to work with potentials. **Any** integer guess for <i>q</i> puts <i>Lq</i> in the zero class. The challenge is to make it stable, nonnegative and recurrent.

For a small example there is a direct recipe. Start with six grains everywhere, stabilize, subtract the result from the original sixes, then stabilize once more. After the subtraction the configuration is in the zero class, since the first stabilization only toppled sites. It has at least three grains everywhere, so it can be obtained by adding grains to the all-threes configuration. That configuration is reachable from any stable one by filling it to three. Hence the final stabilization is recurrent.

### 2. Guess on successively larger squares

The fast computation goes through sides 3, 9, 27, …, 19,683, 59,049. Symmetry reduces each square to the triangle 0 ≤ <i>j</i> ≤ <i>i</i> ≤ (<i>n</i> − 1)/2. Reflect a site into the first quadrant and put the larger coordinate first. Along an axis or diagonal, two or more neighbors can have the same representative. The Laplacian counts each of the four directions.

For each new side <i>n</i>, interpolate the preceding potential bilinearly and scale it by the square of the side ratio. Call the result <i>B</i>. Do the same with the level before that to obtain <i>A</i>. The difference <i>B</i> − <i>A</i> suggests where the next correction should be largest.

The continuum profile gives a scale for the center. In coordinates where the half-side is one, its central value with our sign convention is (1 + <i>d</i>²)/2. Multiplying by (<i>n</i>/2)² and adding an empirical correction gives the target

<p class="sp-eq"><i>Q</i> = (1 + <i>d</i>²)<i>n</i>²/8 − 0.18<i>n</i>.</p>

At 59,049 the target is about 584,056,859. The exact central potential is 584,054,068. The linear term, the extrapolation and the safety margin below are choices for speed. The final checks work independently of their accuracy.

<details class="sp-detail">
<summary>Exact interpolation and correction used in the C code</summary>
<p>For a coarse grid of side <i>k</i>, map a nonnegative index <i>i</i> to ½ + max(2<i>i</i> − 1, 0)<i>k</i>/(2<i>n</i>). Apply this to both coordinates, interpolate using the four neighboring coarse values, multiply by (<i>n</i>/<i>k</i>)² and round to the nearest integer, with ties rounded up. This is <code>seed</code>. A missing grid contributes zero.</p>
<p>Let <i>g</i> = <i>Q</i> − <i>B</i>(0, 0). On the preceding grid let <i>r</i> be its exact center minus the prediction there from the next coarser grid. If <i>g</i> &gt; 0 and <i>r</i> &gt; ⌊<i>n</i>/20⌋, the correction is (<i>B</i> − <i>A</i>)<i>g</i>/(9<i>r</i>). The nine accounts for the change of scale. Otherwise, including when a second coarse grid is unavailable, the correction is the constant <i>g</i>.</p>
<p>Keep only the positive part of the correction, add it to <i>B</i> and round down. Finally add ⌊<i>n</i>/16⌋ + 3 everywhere. Adding a constant inside while keeping the exterior at zero supplies grains along the boundary.</p>
</details>

### 3. Topple in batches

Let <i>s</i> be the sum of the four neighboring potentials. When the current height 4<i>q</i> − <i>s</i> is at least four, perform all topplings currently possible at that site. The entire update is

<p class="sp-eq"><i>q</i> ← min(<i>q</i>, ⌈<i>s</i>/4⌉).</p>

For example, a height of eleven permits two topplings, leaving three. Sweep back and forth along lines of constant <i>i</i> + <i>j</i> until nothing changes. The potential is nonnegative and each toppling decreases its sum, so this phase terminates. A guessed field may still have negative heights. At this stage we know only the upper bound of three.

The portable solver skips blocks of 64 sites whose neighbors have stayed fixed. The optional macOS version processes separated bands of diagonals in parallel. Its inner sweeps allow at most one toppling per site, so at most 224 decrements accumulate between updates of the full integers. This makes the change recoverable from a single byte. A final full-precision sweep checks stability.

### 4. Test recurrence and correct the guess

Increase the potential by one everywhere inside the box. This adds one grain per edge to the sink, hence two at each corner, one along the other boundary sites and zero in the interior. Stabilize again. [Dhar’s burning test](https://people.reed.edu/~davidp/homepage/publications/primer.pdf) asks whether every site topples exactly once.

Why can the program check a single sum? Before the first possible second toppling at a site, each neighbor could have contributed at most one grain. Counting the boundary addition as well, at most four grains arrived. The first toppling already spent four. Its height is therefore at most the initial three, which rules out a second toppling. So each potential either returns to its previous value or stays one higher. Equality of the sums over the triangle forces equality everywhere.

If the test fails, the program adds another uniform offset to the current potential, stabilizes and tries again, doubling the offset for the next retry. It stops with an error if the retry or arithmetic limits are reached. After a successful test it recomputes **every** height and checks the full range from zero to three. Only then does the burning criterion certify recurrence and identify the answer.

### 5. Verify the picture from its pixels

A separate checker reads only the integer heights. It tries a potential whose central row agrees with the adjacent row. The equations along the axis then reduce to a one-dimensional recurrence with a zero exterior value. Off the diagonal each equation forces one new value on the next row. The checker verifies the center, axis and diagonal equations and the wired boundary. A failed guess here would be inconclusive. A successful reconstruction proves membership in the zero class.

For a second recurrence check, start with the sink burned. Delete any site whose height is at least the number of its still unburned neighbors. Continue until no such site remains. On the published data **all 435,877,575 symmetry representatives burned**.

The original computation took about 63 minutes, including a restart with faster parallel sweeps. The largest grid needed two corrections. To recover the counts below, give the center weight one, sites on axes or diagonals weight four, and all other representatives weight eight.

| Grains at a site | Number of sites |
| ---------------: | --------------: |
| 0 | 375,419,169 |
| 1 | 88,185,048 |
| 2 | 1,035,310,992 |
| 3 | 1,987,869,192 |
| **Total** | **3,486,784,401** |

## Code and data
{: #code}

[Download all source files (ZIP)](sandpile-code.zip) · [Verification record](code/verification.txt) · [Back to the picture](#sandpile-figure)

The [short Python program](code/small.py) implements the two stabilizations above. Run it with `python3 small.py` to print the 3 × 3 identity. Change the 3 in `identity(3)` to try another small side.

<details class="sp-detail" markdown="1">
<summary>Read the Python example</summary>

```python
{% include_relative sandpile-identity/code/small.py %}
```

</details>

### Reproduce a smaller run

The [C solver](code/odd_identity.c) accepts odd sides from 3 to 59,049. Start with side 729. In the unzipped directory, compile the solver and the [independent checker](code/check_odd_identity.c) with a C11 compiler.

```sh
cc -std=c11 -O3 odd_identity.c -o solve
cc -std=c11 -O3 check_odd_identity.c -o check
./solve 729 small.bin
./check 729 small.bin
```

Look for 1,232,892 grains and a central potential of 88,873. To compute the large square, run `./solve 59049 large.bin` and then `./check 59049 large.bin`. Allow roughly 2–3 GB of working memory. On macOS, compile the solver with `-DFAST_BANDS` to use the [parallel sweeps](code/odd_identity_bands.h). The solver requires a new output filename.

### Verify the large square without solving it again

The [finest viewer layer](viewer/scale-1.bin) contains the exact heights. The other layers average colors for navigation. Download just this one file, use [unpack.py](code/unpack.py) to expand it, then run the compiled checker.

```sh
curl -fLO https://kilin-math.github.io/sandpile-identity/viewer/scale-1.bin
python3 unpack.py scale-1.bin published.bin
./check 59049 published.bin
```

The unpacked file stores one byte per representative. For centered coordinates (<i>x</i>, <i>y</i>), take the absolute values and put the larger one first.

<p class="sp-eq"><i>i</i> = max(&#124;<i>x</i>&#124;, &#124;<i>y</i>&#124;), &nbsp; <i>j</i> = min(&#124;<i>x</i>&#124;, &#124;<i>y</i>&#124;).</p>

Read the byte at zero-based offset <i>i</i>(<i>i</i> + 1)/2 + <i>j</i>. For example, (−3, 2) and (2, 3) both give <i>i</i> = 3 and <i>j</i> = 2, so both heights are stored at offset 8.

### Make a picture

The [image exporter](code/identity_images.py) and its template in the ZIP create a tiled TIFF, a PNG overview and a standalone viewer. From the same directory, in a Python environment with NumPy, SciPy, Pillow and tifffile installed, run

```sh
python3 identity_images.py 729 small.bin pictures
```

For the full picture use `python3 identity_images.py 59049 published.bin pictures`. Each pixel in the base layer of the TIFF stores the exact height as its palette index.

[Return to the picture](#sandpile-figure) · [Open the full viewer](viewer/)
