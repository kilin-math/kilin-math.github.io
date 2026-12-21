---
layout: page
title: Sandpile identity
permalink: /sandpile-identity/
description: Explore the Abelian sandpile identity on a 59,049 × 59,049 square, down to the number of grains at each site.
---

This is the identity of the Abelian sandpile group on a **59,049 × 59,049** square with a wired boundary. Zoom into the pale center to find a cross just one site wide.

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
</style>

<figure id="sandpile-figure">
  <div class="tools">
    <a class="start" href="viewer/" aria-controls="sandpile-view" aria-expanded="false">Explore the square</a>
    <a href="viewer/" target="_blank" rel="noopener">Open in a new tab ↗</a>
    <a href="overview.png">Overview (PNG)</a>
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

The viewer gives the exact number of grains at every site. The pale square is 24,615 sites across. Away from the two axes, every site in it has two grains. On the axes there is one grain per site, except at the very center, which is empty.

For the corresponding question on squares of even side length, see [The central square of the sandpile identity]({% post_url 2026-12-10-sandpile-identity-central-square %}).
