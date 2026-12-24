---
layout: page
title: Sandpile identity
permalink: /sandpile-identity/
description: Explore the Abelian sandpile identity on a 177,147 × 177,147 square, down to the number of grains at each site.
---

This is the identity of the Abelian sandpile group on a **177,147 × 177,147** square with a wired boundary. The side length is 3<sup>11</sup>. Zoom into the pale center to find a cross just one site wide.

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
    <a class="start" href="viewer-177147/" aria-controls="sandpile-view" aria-expanded="false">Explore the square</a>
    <a href="viewer-177147/" target="_blank" rel="noopener">Open in a new tab ↗</a>
    <a href="viewer-177147/overview.png">Overview (PNG)</a>
    <a href="viewer/">Explore 59,049 × 59,049</a>
    <a href="#story">Story &amp; definition</a>
    <a href="#algorithm">Algorithm</a>
    <a href="#code">Code</a>
  </div>
  <a id="sandpile-preview" href="viewer-177147/" aria-label="Zoom into the sandpile identity">
    <img src="viewer-177147/preview.png" alt="A pale central square surrounded by repeating patterns of curved triangles in the sandpile identity" width="729" height="729" />
  </a>
  <iframe id="sandpile-view" title="Interactive sandpile identity on a 177,147 by 177,147 square" hidden></iframe>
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
    <a href="viewer-177147/#center">See the central cross</a>
    <a href="viewer-177147/#edge">Find the edge of the pale square</a>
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

## How can so many grains add up to zero?
{: #story}

Pick any recurrent sandpile on this square. Add the entire picture to it, site by site, and let the grains tumble. Every site will end up with exactly as many grains as it had before. The picture contains **73,104,456,384 grains**, yet it acts as zero.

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

Add it to itself. Each corner now has four grains. Topple the four corners, then the four edge midpoints, then the center. Every site has toppled once, and the original picture is back. On this tiny grid the identity happens to be exactly the number of edges from each site to the sink. On the large grid, the very same nine numbers appear if you [zoom into the center](viewer-177147/#center).

## Where does the pale square end?
{: #cross}

In the picture above, the pale region looks uniformly filled with twos. At full resolution a cross appears. Along either axis the height drops to one, and where the two axes meet it drops to zero. The viewer puts the origin at that intersection.

Follow the horizontal axis to the right. At <i>x</i> = 36,922 there is still one grain. At <i>x</i> = 36,923 there are two grains. [Look at the transition](viewer-177147/#edge) and move one site up. There the corresponding heights are two and three. Checking every site gives a largest centered square with this pattern of side **2 × 36,922 + 1 = 73,845**. The [59,049 square](viewer/#edge) has a central square of side 24,615.

For an **even** side length the center lies between four sites. The analogous question asks for a square filled entirely with twos. In 2015 [Andrea Sportiello](https://app.icerm.brown.edu/materials/Abstracts/sp-s15-w3/The_limit_shape_of_the_Abelian_Sandpile_identity_%5D_Andrea_Sportiello%2C_Universit%C3%A9_de_Paris_XIII_%28Paris-Nord%29%2C_CNRS_and_LIPN.pdf) announced a remarkably simple prediction for its limiting fraction of the side length. Take the positive root <i>d</i> of

<p class="sp-eq"><i>d</i>(<i>d</i> + ½)(<i>d</i> + 1) = 1.</p>

The fraction is 1 − <i>d</i> ≈ 0.4168436263. [Robin Kaiser](https://arxiv.org/abs/2612.11003) proved that the central square occupies a positive fraction of the side. The [companion article]({% post_url 2026-12-10-sandpile-identity-central-square %}) and [manuscript](/assets/sandpile_central_square_simplified.pdf) explain the formula for the even case.

Multiplying this fraction by 177,147 gives 73,842.60. Compare with the observed 73,845. The even-side limit alone gives neither a rounding rule for odd squares nor the one-site cross.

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

### 2. Use two smaller squares

For odd sides 3, 9, 27, …, 59,049, 177,147, store only the triangle 0 ≤ <i>j</i> ≤ <i>i</i> ≤ (<i>n</i> − 1)/2. Here <i>i</i> and <i>j</i> are the larger and smaller absolute distances from the center. Count a neighbor twice if two directions lead to the same representative. The largest triangle has **3,922,721,025 representatives**.

Suppose that, at corresponding points, the potential is approximately a quadratic plus a linear term in the side length. We want weights that recover both terms from the two previous scales. Since 12/9 − 27/81 = 1 and 12/3 − 27/9 = 1, our first prediction is

<p class="sp-eq"><i>P</i> = round(12 <i>I</i>(<i>q</i><sub><i>n</i>/3</sub>) − 27 <i>I</i>(<i>q</i><sub><i>n</i>/9</sub>)).</p>

To interpolate a grid of side <i>k</i>, map each centered coordinate <i>t</i> to <i>t</i>(<i>k</i> + 1)/(<i>n</i> + 1). The exterior zeros line up. Use bilinear interpolation there, combine both values, then round once to the nearest integer, breaking ties to even. This is the same rule with the other sign convention <i>F</i> = −<i>q</i>.

We also have an empirical estimate for the center, using the number <i>d</i> from the central square.

<p class="sp-eq"><i>Q</i> = (1 + <i>d</i>²)<i>n</i>²/8 − 0.18<i>n</i>.</p>

**Why 0.18?** Write <i>α</i> = (1 + <i>d</i>²)/8. The continuum formula gives the leading term <i>α</i><i>n</i>² at the center. To measure the error in units of one side length, calculate (<i>α</i><i>n</i>² − <i>q</i><sub><i>n</i></sub>(0, 0))/<i>n</i> from the exact central potentials. For sides 6,561, 19,683, 59,049 and 177,147 we obtain 0.1864, 0.2690, 0.2273 and 0.2044, respectively.

The solver uses 0.18 as a rough estimate of this ratio. The saved code specifies the value, but the records give no formula for choosing those particular digits. These measurements are retrospective. They do not establish that the ratio converges. For example, at 177,147 the rounded estimate exceeded the [verified center](code/verification-177147.txt) by 4,325.

The code compares <i>Q</i> with <i>P</i>(0, 0). The sign of this difference matters. A large positive value suggests that much of the interior needs a lift. A lift near the boundary would cost many needless topplings because the potential vanishes just outside the square.

### 3. Choose the correction before solving

**At 59,049** the estimated shortfall was 19,903.80, above the empirical threshold <i>n</i>/5. We used seven eighths of that shortfall as the central correction, then reduced it near the sides and corners. The [first hybrid and its refinement](code/odd_identity_experiments.h) were tuned on samples of a previously computed 59,049 solution. This matters when interpreting the speedup.

<details class="sp-detail">
<summary>Where the edge correction came from, with all four formulas</summary>
<p>On a mesh spaced 60 sites apart we compared the true 59,049 potential with <i>P</i>. We tried piecewise linear functions to cover the shortfall while keeping the excess small. The side slope is larger near the axis. The corner cap follows lines of constant <i>i</i> + <i>j</i>. A further cap reduces the excess near <i>y</i> = 0.46 in the outer part of the triangle. The coefficients are empirical. This procedure gives no a priori bound on the next grid.</p>
<p>Put <i>x</i> = 2<i>i</i>/<i>n</i>, <i>y</i> = 2<i>j</i>/<i>n</i>, <i>e</i> = (<i>n</i> + 1)/2 − <i>i</i> and <i>H</i> = 0.875(<i>Q</i> − <i>P</i>(0, 0)). The refined version uses the following four upper limits on the lift.</p>
<pre><code>side   = max(2e, 3.25e − 3j) + min(n/128, 12e + 12)
corner = max(n/40, 1.25(5n/6 − i − j))
middle = max(0.87H, H − 0.7n max(0, x − 0.44 − 0.25y))
outer  = n(1/32 + max(1.375(0.46 − y), 0.65(y − 0.46))
                + 3 max(0, 0.53 + 0.4y − x))
lift   = floor(min(side, corner, middle, outer))
start  = max(0, P + lift)</code></pre>
<p>For example, one site from the zero exterior, the side cap is at most 27.25, even though the central lift is over 17,000. We start this branch with no uniform addition. If the burn fails, the first retry at 59,049 adds 462.</p>
</details>

**At 177,147** we had no target identity. The two known central values were 584,054,068 and 64,891,092. The fixed rule predicts 5,256,589,332, whereas <i>Q</i> is about 5,256,575,502. The estimated shortfall is **−13,829.86**. The refined algorithm therefore took its other branch, the adaptive prediction with smaller final batches. The same branch is used at 19,683. The fitted edge correction enters through the computation of 59,049.

<details class="sp-detail">
<summary>Exact adaptive prediction for the largest square</summary>
<p>For this branch the coordinate map to a coarse grid of side <i>k</i> is ½ + max(2<i>t</i> − 1, 0)<i>k</i>/(2<i>n</i>). Interpolate both coordinates bilinearly and multiply by (<i>n</i>/<i>k</i>)². Round each scaled value to the nearest integer, breaking ties upward. Denote the two predictions from <i>n</i>/3 and <i>n</i>/9 by <i>B</i> and <i>A</i>, respectively. A missing grid contributes zero.</p>
<p>Let <i>g</i> = <i>Q</i> − <i>B</i>(0, 0). On the preceding grid let <i>r</i> be its exact center minus the corresponding prediction there from the next coarser grid. If <i>g</i> is positive and <i>r</i> exceeds ⌊<i>n</i>/20⌋, use <i>c</i> = <i>g</i>/(9<i>r</i>). Here <i>c</i> ≈ 0.288454494091.</p>
<p>At the center, <i>B</i> = 5,256,486,612 and <i>A</i> = 5,256,178,452. The fixed rule adds one third of their difference, or 102,720. We wanted to add only <i>Q</i> − <i>B</i> ≈ 88,890.14. Dividing by <i>B</i> − <i>A</i> = 308,160 gives the coefficient above. We use the same coefficient at every site.</p>
<p class="sp-eq">start = ⌊<i>B</i> + max(0, <i>c</i>(<i>B</i> − <i>A</i>))⌋ + <i>s</i>.</p>
<p>If the test for the coefficient fails, replace <i>c</i>(<i>B</i> − <i>A</i>) by <i>g</i>. The uniform batch is <i>s</i> = ⌊<i>n</i>/16⌋ + 3, which gives 11,074 at 177,147. Starting with side 3, the program uses this adaptive predictor through side 6,561 with doubling on retries. All interpolation and rounding choices affect the work. Certification uses integers throughout.</p>
</details>

**Why keep only positive corrections?** A toppling decreases the potential at the toppling site by one and leaves it unchanged elsewhere. If the starting potential is too low by 100 at just one site, the algorithm must eventually add at least 100 to the potential everywhere, counting the burning tests. The positive part keeps the prediction at least as high as <i>B</i>. It can also create extra work where <i>B</i> was already too high.

**Did this change the 177,147 calculation?** No. We checked all 3,922,721,025 representatives. The minimum of <i>B</i> − <i>A</i> was 2 at the corner (88,573, 88,573), and the maximum was 309,123. Removing the maximum with zero would give exactly the same initial grid.

To reproduce the check using just the two smaller potentials, evaluate <i>B</i> and <i>A</i> as above for 0 ≤ <i>j</i> ≤ <i>i</i> ≤ 88,573 and record the smallest and largest differences before multiplying by <i>c</i>. For exact integer arithmetic, map each coordinate <i>t</i> to (<i>t</i> + 1)/3 for <i>B</i> and (<i>t</i> + 4)/9 for <i>A</i>. At zero this gives the same values because the three central rows and columns coincide. The factors 9 and 81 cancel the denominators of the bilinear interpolation weights.

### 4. Topple, burn and retry if necessary

If the sum of neighboring potentials is <i>S</i>, the height is 4<i>q</i> − <i>S</i>. A single toppling subtracts one from <i>q</i>. Doing all currently legal topplings there gives

<p class="sp-eq"><i>q</i> ← min(<i>q</i>, ⌈<i>S</i>/4⌉).</p>

For example, eleven grains permit two topplings, leaving three. We can also choose to do just one at a time. Sweep until every height is at most three. This process terminates because the potential stays nonnegative and its sum decreases at every toppling. Some heights can still be negative.

Now increase <i>q</i> by one everywhere inside. This adds one grain per edge to the sink, two at the corners and one elsewhere on the boundary. Stabilize again. [Dhar’s burning test](https://people.reed.edu/~davidp/homepage/publications/primer.pdf) asks whether every site topples exactly once.

No site can topple twice. Before the first such second toppling each neighbor has sent at most one grain. Counting the boundary addition as well, at most four have arrived. The first toppling already spent four. Thus the new potential differs from the previous one by either zero or one at each site. A successful test returns exactly to the previous potential. We also check every height lies between zero and three.

If the burn fails, keep the resulting state, add another uniform batch and repeat. In the adaptive branch at 19,683 and 177,147, retry with <i>s</i>, then ⌈<i>s</i>/2⌉, then ⌈<i>s</i>/8⌉. For the tapered branch start directly with ⌈<i>s</i>/8⌉. Use the small batch through retry five, then double it at each subsequent retry. Each burn itself adds one copy. At 177,147 the solver made **one** retry and used **22,150** copies in all, including the final test.

<details class="sp-detail">
<summary>Why a sufficiently high start needs no retry</summary>
<p>Write <i>q</i>∗ for the unknown exact potential and assume the trial is everywhere at least <i>q</i>∗. At a site of equality, its neighbors are no lower than the exact neighbors, so its height is at most the exact height, hence at most three. It cannot topple. Therefore the potential stays above or equal to <i>q</i>∗ throughout stabilization.</p>
<p>If the stable excess had a positive maximum, take the set of sites attaining it. By recurrence some site there has exact height at least the number of its neighbors in the set. Every edge leaving the set, including an edge to the sink, contributes at least one further grain to its trial height because the excess is integral. That would give a height of at least four, contradicting stability. Hence stabilization already reached <i>q</i>∗.</p>
<p>For 59,049 the first hybrid was short by as much as 186. The refined starting potential exceeded the exact one everywhere by at least 21. We learned both numbers afterwards. The algorithm can work without them because each failure triggers another batch and only a certified result is accepted.</p>
</details>

<details class="sp-detail">
<summary>How the 31-billion-site calculation fits in memory</summary>
<p>The <a href="code/wide_identity.c">large solver</a> evaluates every initial height with three diagonals of 64-bit potentials. It checks the height range before retaining just the lowest byte of each potential. The Laplacian of these residues gives the height modulo 256. To add a large boundary batch it first records exact additional toppling counts in a narrow strip. A site with height above 64 fires ⌊(height − 48)/4⌋ times there. The strip expands as needed and its first untouched ring is checked.</p>
<p>In the main sweeps each site fires at most once per sweep. After its last visit without firing, it had at most three grains. A complete intervening sweep can add at most four from neighbors and costs four for its own firing. The two partial sweeps contribute at most eight more. A site firing on every visit can gain at most four above its initial height. A legal firing can never create a negative height at the fired site. Thus the signed byte range remains sufficient. We check the initial bounds explicitly and reject an out-of-range start.</p>
<p>The code scans blocks of 64 along diagonals. A firing marks its own block and affected neighboring blocks for another visit. Bands separated by an entire 80-diagonal band run in parallel. Each stabilization ends with a complete scan independent of the block flags. A burn changes each potential by zero or one, so equality of the stored bytes is decisive. The final independent checker reconstructs the full integers from the heights.</p>
</details>

### 5. Verify the picture from its pixels

A separate [checker](code/check_wide.c) reads only the integer heights. It tries a potential whose central row agrees with the adjacent row. With this choice the equations on the axis reduce to a one-dimensional recurrence with zero at the exterior. Off the diagonal each equation forces one new value on the next row. The checker verifies the center, axis and diagonal equations and the wired boundary. A failed guess here would be inconclusive. Successful reconstruction proves membership in the zero class. The exact central potential is **5,256,571,177**.

For a second recurrence check, start with the sink burned. Delete any site whose height is at least the number of its still unburned neighbors. Continue until no such site remains. On the 177,147 square **all 3,922,721,025 representatives burned**.

To reproduce the counts below, give the center weight one, sites on axes or diagonals weight four, and all other representatives weight eight.

| Grains at a site | 59,049 square | 177,147 square |
| ---------------: | -------------: | -------------: |
| 0 | 375,419,169 | 3,378,608,393 |
| 1 | 88,185,048 | 793,845,344 |
| 2 | 1,035,310,992 | 9,315,206,576 |
| 3 | 1,987,869,192 | 17,893,399,296 |
| **Sites** | **3,486,784,401** | **31,381,059,609** |
| **Grains** | **8,122,414,608** | **73,104,456,384** |

### How much time did the correction save?

On the 59,049 square, keeping the smaller grids ready, reducing the last batches changed 52 min 15 s to 38 min 33 s. Fixed weights with a staged uniform shift took 24 min 26 s. In a consecutive repeat the first hybrid took 11 min 44 s and the refined hybrid 8 min 6 s. From scratch, including the smaller grids, the original took 1 h 10 min 52 s and the refined hybrid 9 min 23 s.

These timings varied appreciably on the same Mac. The [complete measurements](code/timings-59049.csv) include both the slower and faster runs. A more reproducible measure is the number of topplings. At the final level it is the sum over all sites of the initial potential minus the exact potential plus every uniform addition, including the tests. The refined method reduced the average from 19,994 to 1,896.

For 177,147 the final level ran on a Mac with five workers and two previously computed smaller potentials. **11 h 17 min 30 s** elapsed from launch to file completion, including sleep and a restart from a checkpoint. The final timer in the [log](code/solve-177147.txt) covers only the resumed segment. The [independent verification](code/verification-177147.txt) ran afterwards.

## Code and data
{: #code}

[Download all source files (ZIP)](sandpile-code.zip) · [Instructions](code/README.txt) · [Solver log](code/solve-177147.txt) · [Verification](code/verification-177147.txt) · [Back to the picture](#sandpile-figure)

The [short Python program](code/small.py) implements the two stabilizations above. Run it with `python3 small.py` to print the 3 × 3 identity. Change the 3 in `identity(3)` to try another small side.

<details class="sp-detail" markdown="1">
<summary>Read the Python example</summary>

```python
{% include_relative sandpile-identity/code/small.py %}
```

</details>

### Compute it from scratch

Unzip the source and enter the `sandpile-code` directory. You need Python 3 and a C11 compiler on a 64-bit machine. The numerical calculation has no Python package dependencies. The [driver](code/reproduce.py) compiles the programs, calculates the two smaller potentials, solves the requested square, saves a checkpoint and checks the result. It requires a fresh output directory. First try

```sh
python3 reproduce.py 729 test729
```

Expect 1,232,892 grains, central potential 88,873 and 66,795 burned orbits. For the larger squares, choose the desired command.

```sh
python3 reproduce.py 59049 run10
python3 reproduce.py 177147 run11
```

The second command builds its own smaller grids. Allow at least 16 GB of RAM and 20 GB of free disk space for the large run. The Mac used here has 24 GB of RAM. On macOS the default build uses Dispatch. With an OpenMP compiler on Linux, add `--openmp` for parallel sweeps at the last level. Use `--jobs 5` to specify the number of workers. A sequential build is available with `--serial`.

The large program writes `state` before each main stabilization and periodically during long sweeps. After interruption restart with `python3 reproduce.py 177147 run11 --resume` using the same build and machine. A completed output is never overwritten. See the [README](code/README.txt) for individual compilation commands and how to use existing smaller grids.

### Verify the published heights without solving again

The viewer fetches the relevant tiles as you zoom. The finest tiles encode four heights per byte with the first site in the lowest two bits. The [unpacker](code/unpack_atlas.py) downloads those tiles in order and writes a triangular file of 3,922,721,025 bytes. Use a fresh output name.

```sh
cc -std=c11 -O3 check_wide.c -o check
python3 unpack_atlas.py 177147 https://kilin-math.github.io/sandpile-identity/viewer-177147 published.bin
./check 177147 published.bin
```

To compare all stored heights against a fresh computation use `cmp published.bin run11/177147.bin`. The older [59,049 viewer](viewer/) still uses a [single exact layer](viewer/scale-1.bin) and [its original unpacker](code/unpack.py).

The unpacked file stores one byte per representative. For centered coordinates (<i>x</i>, <i>y</i>), take the absolute values and put the larger one first.

<p class="sp-eq"><i>i</i> = max(&#124;<i>x</i>&#124;, &#124;<i>y</i>&#124;), &nbsp; <i>j</i> = min(&#124;<i>x</i>&#124;, &#124;<i>y</i>&#124;).</p>

Read the byte at zero-based offset <i>i</i>(<i>i</i> + 1)/2 + <i>j</i>. For example, (−3, 2) and (2, 3) both give <i>i</i> = 3 and <i>j</i> = 2, so both heights are stored at offset 8.

### Make the viewer locally

The [atlas builder](code/make_atlas.py) and [template](code/atlas.html.in) generate the exact tiles, area averages, previews and an interactive viewer. From the unzipped directory, run

```sh
python3 -m pip install numpy Pillow
python3 make_atlas.py 177147 published.bin atlas
python3 -m http.server 8000 --bind 127.0.0.1 --directory atlas
```

Open `http://127.0.0.1:8000/` in a recent browser. At 1:1 each pixel is an individual height. Zoom out for the averages of 3 × 3, 9 × 9 and larger blocks. Choose a palette and use **Save view as PNG** to export a crop. For squares through 59,049 the ZIP also includes the [tiled TIFF exporter](code/identity_images.py).

[Return to the picture](#sandpile-figure) · [Open 177,147](viewer-177147/) · [Open 59,049](viewer/)
