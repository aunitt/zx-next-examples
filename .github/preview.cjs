const { existsSync, readFileSync } = require('node:fs')
const { join } = require('node:path')

const ball = [
  ['bottom', 'Bottom edge'],
  ['right', 'Right edge'],
  ['top', 'Top edge'],
  ['left', 'Left edge'],
]

const walk = [
  ['stride', 'Walking right'],
  ['passing', 'Passing pose'],
  ['turn', 'Turning at the right edge'],
  ['return', 'Walking left'],
  ['home', 'Turning at the left edge'],
]

const player = [
  ['idle', 'Waiting for input'],
  ['blink', 'Idle blink'],
  ['right', 'P held'],
  ['left', 'O held'],
  ['both', 'Opposite keys held'],
  ['edge', 'Stopped at the right edge'],
  ['joy-right', 'Kempston right'],
  ['joy-left', 'Kempston left'],
]

const group = [
  ['idle', 'Four unscaled sprites'],
  ['split', 'Right column at X = 256'],
  ['right', 'Anchor at X = 256'],
  ['edge', 'Stopped at the right edge'],
  ['turn', 'First step to the left'],
  ['left', 'Mirrored anchor at X = 256'],
  ['cross', 'Mirrored anchor at X = 255'],
  ['home', 'Last step to the left'],
  ['blink', 'Idle blink'],
]

const scroll = [
  ['idle', 'Starting view'],
  ['moving', '32 pixels to the right'],
  ['split', 'Sun across both edges'],
  ['before', 'Offset 255'],
  ['after', 'Offset 256'],
  ['last', 'Offset 319'],
  ['lap', 'Back to offset 0'],
  ['reverse', 'Reverse through the wrap'],
  ['stopped', 'Stopped at offset 255'],
]

const loop = [
  ['idle', 'Same starting view as 05'],
  ['strip', 'All 80 new columns visible'],
  ['hidden', 'Sun completely out of view'],
  ['cabin', 'Passing the cabin'],
  ['screen', 'Hardware wraps at 320'],
  ['lap', 'One full lap at 400'],
  ['reverse', 'Reverse across the join'],
  ['home', 'Back home after 400 steps left'],
  ['undo', 'Retrace 37 steps'],
]

const timing = [
  ['idle', 'M selects the CPU, D selects DMA'],
  ['cpu', 'At the cabin with memcpy'],
  ['lap', 'Select DMA while stopped'],
  ['dma', 'At the cabin with DMA'],
  ['home', 'Forward lap using DMA'],
  ['reverse', 'Reverse lap with a mid-walk switch'],
]

const sound = [
  ['idle', 'Choose an effect'],
  ['jump', 'Jump with tone only'],
  ['leaves', 'Rustling leaves with noise only'],
]

const stereo = [
  ['idle', 'Choose a position'],
  ['left', 'Left on A'],
  ['centre', 'Centre on B in ABC mode'],
  ['right', 'Right on C in ABC mode'],
  ['walk', 'Walking through the centre on C in ACB mode'],
  ['replaced', 'Right interrupts the walk'],
  ['stopped', 'Space stops playback'],
]

const tune = [
  ['playing', 'Foxglove Lane with all three parts'],
  ['muted', 'Listen to the pluck and bass without the lead'],
  ['paused', 'Paused in the second bar'],
  ['restart', 'Back to the first bar'],
]

const birds = [
  ['idle', 'Three birds on their perches'],
  ['left', 'Call on the left'],
  ['centre', 'Both speakers while a bird flies past'],
  ['right', 'Reply on the right'],
  ['reply', 'Automatic call and response'],
  ['stopped', 'Automatic mode off'],
]

const interrupt = [
  ['playing', 'One line interrupt per frame'],
  ['paused', 'The clock keeps running through pause'],
  ['skipped', 'Three missed updates after holding S'],
  ['cleared', 'Eight frames since clearing the counters with C'],
]

const ctcMusic = [
  ['playing', 'Line interrupts count frames and CTC ticks advance the tune'],
  ['skipped', 'The tune kept playing through three missed screen updates'],
  ['faster', 'More screen frames than music ticks after switching to 60 Hz'],
  ['paused', 'Paused music with the display still running'],
  ['cleared', 'Clear all three counters while paused'],
]

const camera = [
  ['idle', 'Fox at 160, camera at 0'],
  ['edge', '48 steps before the camera follows'],
  ['sign', 'Passing the sign at world position 240'],
  ['follow', 'The camera follows the fox past the sign'],
  ['left-edge', 'Sign leaving the screen'],
  ['right-edge', 'Sign returning on the other side'],
  ['lap', 'One camera lap and back to the centre'],
  ['reverse', 'Passing the same sign on the way back'],
  ['home', 'Both scrolling offsets restored'],
]

const tilemap = [
  ['idle', 'The trail at sunset'],
  ['seven', 'Seven pixels into the first tile'],
  ['eight', 'A whole column of tiles'],
  ['nine', 'One pixel into the next tile'],
  ['cabin', 'The tiled cabin and path'],
  ['backdrop', 'Holding T while walking'],
  ['restored', 'Releasing T restores the foreground'],
  ['edge', 'Final pixel before the hardware offset wraps'],
  ['lap', 'One lap with a different hardware offset'],
  ['reverse', 'Crossing the world seam backwards'],
  ['pine', 'Pine tip at the right edge'],
  ['clearing', 'The gap between the trees at the right edge'],
  ['home', 'Back at the original view'],
]

const parallax = [
  ['idle', 'CAM and SKY start at zero'],
  ['start', 'The camera is about to follow'],
  ['half', 'CAM 112, SKY 056 at half speed'],
  ['full', 'CAM 112, SKY 112 with Space held'],
  ['before', 'One step before the world wraps'],
  ['lap', 'One lap, the mountains are halfway round'],
  ['two', 'Two laps restore the original view'],
  ['reverse', 'Turning back at half speed'],
  ['wrap', 'Crossing the seam backwards'],
  ['sky', 'Holding T reveals Layer 2'],
  ['restored', 'The foreground returns'],
]

const copper = [
  ['sunset', 'Dithered Copper sunset'],
  ['stepped', 'Holding D shows the Copper colours without dithering'],
  ['original', 'Holding C restores the original palette'],
  ['restored', 'The gradient returns'],
  ['cabin', 'Walking past the cabin'],
  ['bands', 'Holding C while walking'],
  ['resumed', 'Releasing C brings the dithered gradient back'],
]

const fixedSky = [
  ['start', 'The striped sun above the valley'],
  ['walk', 'The camera is about to move'],
  ['peak', 'A ridge crosses the sun at CAM 096'],
  ['clear', 'M reveals the complete sun and stars'],
  ['ridges', 'T hides the foreground'],
  ['cabin', 'All layers visible at the cabin'],
  ['lap', 'One lap, a new peak'],
  ['two', 'Two laps restore the moving pose'],
  ['reverse', 'Reversing across both seams'],
  ['matched', 'Matching mountain and forest speeds'],
]

const owl = [
  ['enter', 'Entering from the right'],
  ['up', 'Wings raised'],
  ['down', 'Downstroke'],
  ['sun', 'Gliding across the sun'],
  ['held', 'Space holds the owl while the fox walks'],
  ['leave', 'Clipped at the left edge'],
  ['clear', 'The sky restored'],
  ['repeat', 'The next flight'],
  ['legacy', 'Version check on the older core'],
]

const scrollingOwl = [
  ['split', 'One wing spans both ends of the bitmap'],
  ['sun', 'Gliding over the sun'],
  ['held', 'Owl held still as a ridge passes behind'],
  ['lap', 'Mountains back at the start'],
  ['hidden', 'Layer 2 hidden'],
  ['ridges', 'Foreground hidden'],
  ['reverse', 'Clipped and split on the way back'],
  ['clear', 'Last patch restored'],
  ['legacy', 'Version check on the older core'],
]

const pickup = [
  ['sign', 'The sign sets HIT without collecting the apple'],
  ['approach', 'The apple comes into view'],
  ['puff', 'The first pickup'],
  ['collected', 'Back across the empty spot'],
  ['reset', 'R restores the apple'],
  ['legacy', 'Version check on the older core'],
]

const motion = [
  ['start', 'RAMP at rest'],
  ['ramp', 'Half speed after four frames'],
  ['coast', 'Coasting after releasing P'],
  ['brake', 'O held while the fox still moves right'],
  ['snap', 'SNAP reverses immediately'],
  ['pickup', 'The apple collected in RAMP'],
  ['legacy', 'Version check on the older core'],
]

const jump = [
  ['start', 'Ready to jump'],
  ['rise', 'Paws out on take-off'],
  ['peak', 'At the top of the jump'],
  ['fall', 'Coming down with the paws lowered'],
  ['land', 'Landed with Space still held'],
  ['leap', 'Kempston fire while moving left'],
  ['below', 'Under the apple on the path'],
  ['pickup', 'Apple collected in the air'],
  ['legacy', 'Version check on the older core'],
]

const meadow = [
  ['start', 'Red and green apples from one drawing'],
  ['first', 'The first apple and its puff'],
  ['skip', 'Jumping over a green apple'],
  ['cottage', 'Two collected at the cottage'],
  ['third', 'Three collected, one to find'],
  ['return', 'Walking back for the missing apple'],
  ['full', 'All four collected'],
  ['reset', 'A fresh set of apples'],
]

const lane = [
  ['home', 'Outside Pip’s cottage'],
  ['left', 'The left end of the lane'],
  ['sign', 'The camera starts to follow'],
  ['lamps', 'Green apple beside the lamps'],
  ['flowers', 'Flowers on the way to the pines'],
  ['pines', 'Seven pixels into column 256'],
  ['far', 'Jumping at the far end'],
  ['return', 'Back past the empty pickup spot'],
]

const wood = [
  ['home', 'Outside the cottage'],
  ['approach', 'Shortcut 2 in the open meadow'],
  ['threshold', 'The first shrubs'],
  ['middle', 'Walking into the wood'],
  ['canopy', 'The canopy covers the sun'],
  ['deep', 'Under the trees'],
  ['return', 'Walking back towards the meadow'],
  ['fence', 'Shortcut 5 at the far fence'],
  ['shortcut', 'Shortcut 3 among the first trees'],
]

const plants = [
  ['meadow', 'Meadow pines and sunset'],
  ['thinning', 'The last few pines'],
  ['edge', 'Ferns among the trees'],
  ['fade', 'The sunset border fading'],
  ['canopy', 'Dark blue above the verge as the canopy closes'],
  ['wood', 'Solid night colour under the canopy'],
  ['bands', 'G brings back the bands from Example 33'],
  ['restored', 'G returns to the solid border'],
  ['clearing', 'The last mushrooms by the far fence'],
]

const appleTree = [
  ['tree', 'Shortcut 4 beside the apple tree'],
  ['passed', 'Walking past leaves the apple in place'],
  ['underneath', 'Ready to jump'],
  ['jump', 'Reaching the apple'],
  ['puff', 'A puff among the leaves'],
  ['empty', 'Back on the path with one apple'],
  ['return', 'An empty branch after leaving and returning'],
  ['edge', 'The restored tree leaving the screen'],
  ['back', 'Walking back towards the apple'],
]

const canopy = [
  ['tree', 'Shortcut 4 beside the taller tree'],
  ['passed', 'Walking under the apple'],
  ['edge', 'The crown and branch leaving together'],
  ['entering', 'Retracing the same edge'],
  ['back', 'Back under the crown on foot'],
  ['sky', 'The fixed sky restored at home'],
  ['branch', 'Under the left fork'],
  ['puff', 'Picking the apple'],
]

const fallenLog = [
  ['approach', 'The log beyond the apple tree'],
  ['short', 'An early jump comes up short'],
  ['stopped', 'Resting against the wood with P held'],
  ['rise', 'Taking off from a standstill'],
  ['above', 'Clear of the twig'],
  ['landed', 'Back on the path'],
  ['reverse', 'Stopped on the other side with O held'],
  ['back', 'Back across towards the tree'],
  ['puff', 'Collecting the apple on the way home'],
]

const wren = [
  ['approach', 'A wren on the nesting box'],
  ['singing', 'A greeting from the left'],
  ['together', 'Pip passes underneath'],
  ['receding', 'A last chirp from the right'],
  ['return', 'Back towards the meadow lanterns'],
]

const river = [
  ['flow', 'The sunset reflected between the banks'],
  ['drift', 'The next wave under the same sky'],
  ['still', 'Still water with R'],
  ['open', 'Layer 2 on its own with T held'],
  ['broad', 'Eight broad bands with B'],
]

const riverbank = [
  ['clearing', 'Out of the wood with shortcut 5'],
  ['approach', 'The sunset and reflection enter together'],
  ['bank', 'Pip stops at the water'],
  ['leap', 'A jump on the near bank'],
  ['return', 'Back towards the wood'],
]

const examples = [
  ['01 · Bouncing ball', '01-bouncing-ball', ball],
  ['02 · Walking character', '02-walking-character', walk],
  ['03 · Player movement', '03-player-movement', player],
  ['04 · Grouped fox', '04-grouped-fox', group],
  ['05 · Horizontal scrolling', '05-horizontal-scrolling', scroll],
  ['06 · A longer loop', '06-longer-loop', loop],
  ['07 · Timing memcpy and DMA', '07-dma-timing', timing],
  ['08 · AY sound effects', '08-ay-sound', sound],
  ['09 · Stereo footsteps', '09-stereo', stereo],
  ['10 · An AY tune', '10-ay-tune', tune],
  ['11 · DAC birdsong', '11-dac-birdsong', birds],
  ['12 · Line interrupts', '12-line-interrupt', interrupt],
  ['13 · CTC music clock', '13-ctc-music', ctcMusic],
  ['14 · Follow the fox', '14-camera', camera],
  ['15 · A tiled foreground', '15-tilemap', tilemap],
  ['16 · Parallax scrolling', '16-parallax', parallax],
  ['17 · Copper sunset', '17-copper', copper],
  ['18 · Fixed sun and stars', '18-fixed-sky', fixedSky],
  ['19 · Owl at sunset', '19-owl', owl],
  ['20 · Scrolling owl', '20-scrolling-owl', scrollingOwl],
  ['21 · Banked fox artwork', '21-banked-fox', scrollingOwl],
  ['22 · Sunset border', '22-sunset-border', [...scrollingOwl, ['sixty', 'Full border at 60 Hz']]],
  ['23 · Background music', '23-background-music', [...scrollingOwl, ['sixty', 'The same walk at 60 Hz']]],
  ['24 · AY chime', '24-ay-chime', [...scrollingOwl, ['sixty', 'Chime over the sun at 60 Hz']]],
  ['25 · Sampled birdsong', '25-birdsong', [...scrollingOwl, ['sixty', 'Bird and chime at 60 Hz']]],
  ['26 · Collect the apple', '26-apple', pickup],
  ['27 · Stereo footsteps', '27-footsteps', pickup],
  ['28 · Acceleration and braking', '28-acceleration', motion],
  ['29 · Jumping and gravity', '29-jump', jump],
  ['30 · Pip in four bits', '30-four-bit', jump],
  ['31 · Meadow apples', '31-meadow', meadow],
  ['32 · A longer lane', '32-lane', lane],
  ['33 · Into the wood', '33-wood', wood],
  ['34 · Woodland undergrowth', '34-undergrowth', plants],
  ['35 · The first apple tree', '35-apple-tree', appleTree],
  ['36 · A taller apple tree', '36-canopy', canopy],
  ['37 · A fallen log', '37-log', fallenLog],
  ['38 · Banking the smaller sprites', '38-artwork', fallenLog],
  ['39 · A wren in the meadow', '39-bird', wren],
  ['40 · Sunset on the river', '40-river', river],
  ['41 · Down to the riverbank', '41-riverbank', riverbank],
  ['42 · A wider river', '42-wide-river', riverbank],
  ['43 · Mr Badger and his punt', '43-badger', [
    ['approach', 'The stern comes into view'],
    ['bank', 'Mr Badger at the landing'],
    ['blink', 'A blink under the flat cap'],
    ['leap', 'Pip jumps as the punt bobs'],
    ['return', 'Leaving the ferry behind'],
    ['home', 'Back home with shortcut 1'],
  ]],
  ['44 · The apple fare', '44-fare', [
    ['approach', 'The ferry comes into view'],
    ['price', 'Mr Badger names his fare'],
    ['hint', 'A hint for Pip'],
    ['away', 'The bubble disappears as Pip leaves'],
    ['full', 'The last apple in the basket'],
    ['welcome', 'Four apples and an invitation'],
    ['jump', 'The bubble makes room for a jump'],
    ['reset', 'A fresh count after R'],
  ]],
]

function screen(directory, [file, label]) {
  const path = join(directory, file + '.png')
  if (!existsSync(path)) return `<section><h2>${label}</h2><p>No capture</p></section>`

  const png = readFileSync(path, 'base64')
  return `<section><h2>${label}</h2>
    <button aria-label="Enlarge ${label}" aria-expanded="false">
      <img alt="${label}" src="data:image/png;base64,${png}">
    </button></section>`
}

function report(sha, passed, examplesOnPage) {
  const gallery = (folder, screens) => {
    const directory = join(process.env.RUNNER_TEMP, 'results', 'examples', folder, 'build')
    return screens.map(item => screen(directory, item)).join('\n')
  }

  return `<!doctype html>
<html lang="en">
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>JNEXT screenshots</title>
<style>
  :root { color-scheme: light dark; font: 15px system-ui, sans-serif }
  body { margin: 1rem }
  header { display: flex; flex-wrap: wrap; gap: 1rem; align-items: center }
  h1 { font-size: 1.2rem; margin: 0 }
  h2 { font-size: 1rem; font-weight: 500 }
  strong { color: light-dark(#b42318, #ff9389) }
  .pass { color: light-dark(#116329, #63dc89) }
  main { display: grid; grid-template-columns: repeat(2, 1fr); gap: 1rem; margin: 1rem 0 }
  @media (max-width: 660px) { main { grid-template-columns: 1fr } }
  button { width: 100%; padding: 0; border: 0; cursor: zoom-in }
  img { display: block; width: 100%; image-rendering: pixelated }
  section:has([aria-expanded=true]) { grid-column: 1 / -1 }
  button[aria-expanded=true] { cursor: zoom-out; max-width: 960px }
</style>
<header>
  <h1>JNEXT</h1>
  ${passed ? '<strong class="pass">Tests passed</strong>' : '<strong>Build or tests failed</strong>'}
  <code>${sha.slice(0, 7)}</code>
</header>
  ${examplesOnPage.map(([title, folder, screens]) =>
    `<h2>${title}</h2><main>${gallery(folder, screens)}</main>`
  ).join('\n')}
<footer>Select a screenshot to zoom. Open <b>JNEXT downloads</b> for files and logs.</footer>
<script>
  for (const button of document.querySelectorAll('button')) {
    button.onclick = () => {
      const zoom = button.getAttribute('aria-expanded') === 'false'
      button.setAttribute('aria-expanded', zoom)
      button.setAttribute('aria-label', (zoom ? 'Shrink ' : 'Enlarge ') + button.firstElementChild.alt)
    }
  }
</script>
</html>`
}

module.exports = async ({ github, context }) => {
  const pr = context.payload.pull_request
  const target = { ...context.repo, pull_number: pr.number }
  // A slow run or a rerun of an earlier commit must not replace newer results.
  const { data: current } = await github.rest.pulls.get(target)
  if (current.state !== 'open' || current.head.sha !== pr.head.sha) return

  const publish = (name, type, body) =>
    github.request('PUT /repos/{owner}/{repo}/pulls/{pull_number}/artifacts/{name}', {
      ...target, name, type, body, commit_oid: pr.head.sha,
    })

  const { TEST_RESULT, RESULTS_URL, PROGRAMS_URL } = process.env
  const passed = TEST_RESULT === 'success'
  // GitHub rejected 21–30 together at over 1 MB. Give the larger
  // scenes five examples per page. Keep the same ranges if captures fail.
  for (let start = 0; start < examples.length;) {
    const pageSize = start < 20 ? 10 : 5
    const page = examples.slice(start, start + pageSize)
    const first = page[0][0].slice(0, 2)
    const last = page[page.length - 1][0].slice(0, 2)
    await publish(`JNEXT screenshots ${first}-${last}`, 'embedded_html',
      report(pr.head.sha, passed, page))
    start += pageSize
  }

  // GitHub's HTML preview blocks navigation. Markdown lets reviewers open the links.
  const run = `${context.payload.repository.html_url}/actions/runs/${context.runId}`
  const links = [`[View workflow run](${run})`]
  if (RESULTS_URL) links.push(`[Logs and screenshots](${RESULTS_URL})`)
  if (passed && PROGRAMS_URL) links.push(`[Download all examples (ZIP)](${PROGRAMS_URL})`)
  await publish('JNEXT downloads', 'generic', links.join(' · '))
}
