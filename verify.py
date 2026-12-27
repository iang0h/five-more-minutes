"""Check the actual decoded film, including presentation timestamps and duplicate pictures."""
import json
import subprocess as sp
import sys
from fractions import Fraction

path = sys.argv[1]
meta = json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',path]))
video, audio = meta['streams']
def require(test, message):
    if not test:
        raise SystemExit(message)
require((video['width'], video['height']) == (1920,1080), 'Wrong frame size')
require(video['avg_frame_rate'] == '24/1', 'Wrong frame rate')
require(audio['codec_type']=='audio' and abs(float(audio['duration'])-240)<0.05, 'Check audio')
require(abs(float(video['duration'])-240)<.001, 'Check picture duration')
cmd = ['ffmpeg','-xerror','-v','error','-threads','4','-i',path,'-map','0:v:0','-fps_mode','passthrough','-f','framemd5','-']
hashes = set()
count = 0
with sp.Popen(cmd, stdout=sp.PIPE, text=True) as proc:
    for row in proc.stdout:
        if row.startswith('#tb 0:'):
            require(Fraction(row.split(':')[1].strip())==Fraction(1,24), 'Check time base')
        if row.startswith('#'):
            continue
        fields = row.strip().split(',')
        require(int(fields[2])==count, f'Timestamp discontinuity at frame {count}')
        hashes.add(fields[-1].strip())
        count += 1
    require(proc.wait()==0, 'Decode failed')
print(f'{count} frames, {len(hashes)} distinct decoded pictures, {video["width"]}x{video["height"]}, {video["avg_frame_rate"]} fps, {audio["duration"]} s audio')
require(count==len(hashes)==5760, 'Missing or repeated pictures')
