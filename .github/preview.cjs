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

function screen(directory, [file, label]) {
  const path = join(directory, file + '.png')
  if (!existsSync(path)) return `<section><h2>${label}</h2><p>No capture</p></section>`

  const png = readFileSync(path, 'base64')
  return `<section><h2>${label}</h2>
    <button aria-label="Enlarge ${label}" aria-expanded="false">
      <img alt="${label}" src="data:image/png;base64,${png}">
    </button></section>`
}

function report(sha, passed) {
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
<h2>01 · Bouncing ball</h2>
<main>${gallery('01-bouncing-ball', ball)}</main>
<h2>02 · Walking character</h2>
<main>${gallery('02-walking-character', walk)}</main>
<h2>03 · Player movement</h2>
<main>${gallery('03-player-movement', player)}</main>
<h2>04 · Grouped fox</h2>
<main>${gallery('04-grouped-fox', group)}</main>
<h2>05 · Horizontal scrolling</h2>
<main>${gallery('05-horizontal-scrolling', scroll)}</main>
<h2>06 · A longer loop</h2>
<main>${gallery('06-longer-loop', loop)}</main>
<h2>07 · Timing memcpy and DMA</h2>
<main>${gallery('07-dma-timing', timing)}</main>
<h2>08 · AY sound effects</h2>
<main>${gallery('08-ay-sound', sound)}</main>
<h2>09 · Stereo footsteps</h2>
<main>${gallery('09-stereo', stereo)}</main>
<h2>10 · An AY tune</h2>
<main>${gallery('10-ay-tune', tune)}</main>
<h2>11 · DAC birdsong</h2>
<main>${gallery('11-dac-birdsong', birds)}</main>
<h2>12 · Line interrupts</h2>
<main>${gallery('12-line-interrupt', interrupt)}</main>
<h2>13 · CTC music clock</h2>
<main>${gallery('13-ctc-music', ctcMusic)}</main>
<h2>14 · Follow the fox</h2>
<main>${gallery('14-camera', camera)}</main>
<h2>15 · A tiled foreground</h2>
<main>${gallery('15-tilemap', tilemap)}</main>
<h2>16 · Parallax scrolling</h2>
<main>${gallery('16-parallax', parallax)}</main>
<h2>17 · Copper sunset</h2>
<main>${gallery('17-copper', copper)}</main>
<h2>18 · Fixed sun and stars</h2>
<main>${gallery('18-fixed-sky', fixedSky)}</main>
<h2>19 · Owl at sunset</h2>
<main>${gallery('19-owl', owl)}</main>
<h2>20 · Scrolling owl</h2>
<main>${gallery('20-scrolling-owl', scrollingOwl)}</main>
<h2>21 · Banked fox artwork</h2>
<main>${gallery('21-banked-fox', scrollingOwl)}</main>
<h2>22 · Sunset border</h2>
<main>${gallery('22-sunset-border', [...scrollingOwl, ['sixty', 'Full border at 60 Hz']])}</main>
<h2>23 · Background music</h2>
<main>${gallery('23-background-music', [...scrollingOwl, ['sixty', 'The same walk at 60 Hz']])}</main>
<h2>24 · AY chime</h2>
<main>${gallery('24-ay-chime', [...scrollingOwl, ['sixty', 'Chime over the sun at 60 Hz']])}</main>
<h2>25 · Sampled birdsong</h2>
<main>${gallery('25-birdsong', [...scrollingOwl, ['sixty', 'Bird and chime at 60 Hz']])}</main>
<h2>26 · Collect the apple</h2>
<main>${gallery('26-apple', pickup)}</main>
<h2>27 · Stereo footsteps</h2>
<main>${gallery('27-footsteps', pickup)}</main>
<h2>28 · Acceleration and braking</h2>
<main>${gallery('28-acceleration', motion)}</main>
<h2>29 · Jumping and gravity</h2>
<main>${gallery('29-jump', jump)}</main>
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
  await publish('JNEXT screenshots', 'embedded_html', report(pr.head.sha, passed))

  // GitHub's HTML preview blocks navigation. Markdown lets reviewers open the links.
  const run = `${context.payload.repository.html_url}/actions/runs/${context.runId}`
  const links = [`[View workflow run](${run})`]
  if (RESULTS_URL) links.push(`[Logs and screenshots](${RESULTS_URL})`)
  if (passed && PROGRAMS_URL) links.push(`[Download all examples (ZIP)](${PROGRAMS_URL})`)
  await publish('JNEXT downloads', 'generic', links.join(' · '))
}
