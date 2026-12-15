// Bay Signal • 100 four-beat bars at 100 BPM • one pass = 4:00
setcpm(25)

const skyline = note(mini('<[d3,f3,a3,e4] [bb2,d3,f3,a3] [f3,a3,c4,g4] [c3,e3,g3,d4]>'))
  .s('sawtooth').attack(.31).release(.6).room(.33)
  .lpf(sine.range(540, 1650).slow(16)).gain(.15)
const motor = note(mini('<[d2 d3 d2 a2]*2 [bb1 bb2 bb1 f2]*2 [f2 f3 f2 c3]*2 [c2 c3 c2 g2]*2>'))
  .s('square').clip(.64).lpf(430).decay(.11).sustain(.24).gain(.22)
const lights = note(mini('<[a4 d5 f5 e5]*2 [a4 bb4 d5 f5]*2 [g4 a4 c5 f5]*2 [g4 c5 e5 d5]*2>'))
  .s('triangle').clip(.36).delay(.24).pan(sine.range(.24,.76).slow(4)).gain(.17)
const signal = note(mini('<[~ a4 ~ d5 ~ ~ c5 ~] [a4 ~ ~ ~ f4 ~ ~ ~] [~ g4 a4 ~ c5 ~ ~ ~] [g4 ~ ~ ~ ~ ~ e4 ~]>'))
  .s('sawtooth').lpf(1850).attack(.045).release(.21).vib(4).vibmod(.13)
  .room(.24).delay(.21).gain(.19)
const drive = stack(
  note(mini('f1*4')).s('sine').penv(24).pdecay(.05).decay(.27).sustain(0).gain(.63),
  s(mini('~ white ~ white')).lpf(3900).decay(.17).sustain(0).room(.18).gain(.29),
  s(mini('[~ white]*4')).hpf(6900).decay(.07).sustain(0).gain(.11)
)

arrange(
  [8, skyline],
  [16, stack(skyline, motor, lights)],
  [16, stack(skyline, motor, drive, signal)],
  [8, stack(skyline, lights.slow(2))],
  [16, stack(skyline, motor, drive, lights.rev())],
  [16, stack(skyline, motor, drive, lights, signal)],
  [12, stack(skyline, motor, signal.slow(2))],
  [8, stack(skyline, lights.slow(2))]
)
