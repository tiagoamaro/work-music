// Soft Hours • 600 four-beat bars at 80 BPM • one pass = 30:00
// Paste the entire score into https://strudel.cc/ and press play.
setcpm(20)

const dust = s('pink').attack(.16).release(.3).hpf(700).lpf(3400).gain(.034)
const brush = s(mini('~ pink ~ pink')).late(.016).decay(.13).sustain(0).lpf(2600).gain(.24)
const ticks = s(mini('[~ white]*4')).late(.027).hpf(6300).decay(.05).sustain(0)
  .gain(mini('<[0.10 0.06 0.08 0.05] [0.08 0.05 0.09 0.04]>'))
const thump = note(mini('<[f1 ~ ~ [~ f1] ~ f1 ~ ~] [f1 ~ ~ ~ [f1 ~] ~ ~ ~]>'))
  .s('sine').penv(15).pdecay(.04).decay(.24).sustain(0).gain(.55)
const pocket = stack(thump, brush, ticks)
const half = stack(thump, brush.slow(2))

// A two-bar reply leaves space for the chord changes.
const windowSeat = mini('<[~ e5 ~ d5 ~ b4 ~ ~] [a4 ~ ~ ~ ~ ~ ~ ~]>')
const chapter = (changes, roots, reply, warmth, beat) => {
  const keys = note(changes).s('triangle').attack(.025).decay(1.2)
    .sustain(.16).release(.49).lpf(warmth).room(.23).gain(.24)
  const low = note(roots).s('sine').attack(.05).clip(.68).release(.28).gain(.39)
  const bell = note(reply).s('sine').attack(.012).decay(.52).sustain(.04)
    .release(.34).delay(.19).room(.32).gain(.21)
  const echo = bell.slow(2).pan(.65).gain(.13)
  return arrange(
    [8, stack(keys, echo)],
    [16, stack(keys, low, beat)],
    [16, stack(keys, low, beat, bell)],
    [8, stack(keys, low, echo)],
    [16, stack(keys, low, beat, bell.rev())],
    [8, stack(keys, echo)]
  )
}

const air = note(mini('<[a3,c4,e4,b4] [g3,b3,d4,a4]>')).slow(2)
  .s('triangle').lpf(620).attack(.8).release(1.2).room(.38).gain(.16)
const suite = arrange(
  [12, stack(air, note(windowSeat).slow(2).s('sine').gain(.11).room(.4))],
  // Glass Meridian
  [72, chapter(mini('<[a3,c4,e4,b4] [g3,b3,d4,a4] [f3,a3,c4,e4] [e3,g3,b3,d4]>'),
    mini('<a2 g2 f2 e2>'), windowSeat, 1400, pocket)],
  // Terrace Lights
  [72, chapter(mini('<[f3,a3,c4,e4] [g3,b3,d4,e4] [e3,g3,b3,d4] [a3,c4,e4,g4]>'),
    mini('<f2 g2 e2 a2>'), mini('<[c5 ~ ~ a4 ~ g4 ~ ~] [~ b4 d5 ~ ~ ~ e5 ~]>'), 1700, pocket)],
  // Perihelion
  [72, chapter(mini('<[d3,f3,a3,c4] [e3,g3,b3,d4] [f3,a3,c4,g4] [g3,b3,d4,f4]>'),
    mini('<d2 e2 f2 g2>'), mini('<[~ a4 c5 ~ ~ e5 ~ c5] [b4 ~ ~ g4 ~ ~ ~ ~]>'), 1900, pocket)],
  // Negative Space
  [72, chapter(mini('<[c4,e4,g4,b4] [b3,d4,g4,a4] [a3,c4,e4,g4] [g3,b3,d4,a4]>'),
    mini('<c2 b1 a1 g1>'), mini('<[~ ~ g4 ~ ~ e4 ~ ~] [~ ~ ~ d4 ~ ~ ~ ~]>'), 1200, half)],
  // Tidal Maps
  [72, chapter(mini('<[f3,a3,c4,g4] [a3,c4,e4,g4] [g3,b3,d4,f4] [g3,c4,e4,b4]>'),
    mini('<f2 a2 g2 c2>'), mini('<[a4 ~ g4 ~ c5 ~ ~ ~] [~ e5 ~ ~ d5 ~ ~ ~]>'), 1050, half)],
  // Paper Windows
  [72, chapter(mini('<[d3,f3,a3,e4] [g3,b3,d4,a4] [e3,g3,b3,d4] [a3,c4,e4,b4]>'),
    mini('<d2 g2 e2 a2>'), mini('<[~ f4 ~ a4 ~ ~ c5 ~] [~ b4 ~ ~ ~ a4 ~ ~]>'), 920, half)],
  // High Cirrus
  [72, chapter(mini('<[f3,a3,c4,e4] [e3,g3,b3,d4] [d3,f3,a3,c4] [g3,b3,d4,a4]>'),
    mini('<f2 e2 d2 g2>'), mini('<[~ ~ e5 ~ ~ c5 ~ ~] [~ ~ ~ ~ d5 ~ ~ ~]>'), 780, silence)],
  // Rain on Vega
  [72, chapter(mini('<[a3,c4,e4,g4] [e3,g3,b3,d4] [f3,a3,c4,e4] [g3,b3,d4,a4]>'),
    mini('<a2 e2 f2 g2>'), windowSeat, 650, silence)],
  [12, air]
)
stack(suite, dust)
