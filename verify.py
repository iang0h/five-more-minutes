"""Check the actual decoded film, including presentation timestamps and duplicate pictures."""
import json
import subprocess as sp
import sys
from fractions import Fraction
from pathlib import Path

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
# Compare native packet times before the decoder can round them to frame ticks.
def packets(source, stream, fields, extra=()):
    return json.loads(sp.check_output([
        'ffprobe','-v','error','-select_streams',stream,'-show_packets',
        '-show_entries','packet='+fields,*extra,'-of','json',str(source)
    ]))['packets']

ticks = Fraction(video['time_base'])
times = sorted(int(p['pts']) for p in packets(path,'v:0','pts'))
require(len(times)==5760 and all(pts*ticks==Fraction(i,24)
        for i,pts in enumerate(times)), 'Nonuniform video packet timestamps')

# finish.sh copies AAC. Verify both its payload and when each packet plays.
def score(source):
    rows=packets(source,'a:0','pts_time,duration_time,data_hash',
                 ('-show_data_hash','sha256'))
    return [(p['pts_time'],p['duration_time'],p['data_hash']) for p in rows]

reference=Path(__file__).resolve().parent/'audio'/'harbour.m4a'
require(score(path)==score(reference),'Soundtrack or audio timing changed')
sp.run(['ffmpeg','-v','error','-xerror','-i',path,'-map','0:a:0','-f','null','-'],
       check=True)
print('Original audio packets and timing match. Audio decode passed.',flush=True)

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
