from pathlib import Path
text="""[Script Info]
ScriptType: v4.00+
PlayResX: 1280
PlayResY: 720
YCbCr Matrix: TV.709
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Story,DejaVu Serif,38,&H00ECF8FF,&HFFFFFF,&H40190E0B,&H700F0808,0,0,0,0,100,100,0,0,1,1.3,1.5,2,35,35,38,1
Style: Title,Playfair Display,77,&H00E6F6FF,&HFFFFFF,&H6027191A,&H80251510,0,1,0,0,100,100,0,0,1,1,2,8,30,30,48,1
Style: Small,DejaVu Sans,21,&H00E6F6FF,&HFFFFFF,&H6027191A,&H80251510,0,0,0,0,100,100,3,0,1,1,1,8,30,30,145,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""
def tm(t):return f'0:{t//60:02d}:{t%60:02d}.00'
def line(a,b,s,style='Story'):
 global text
 text+=f'Dialogue: 0,{tm(a)},{tm(b)},{style},,0,0,0,,{{\\fad(420,480)}}{s}\n'
line(2,9,'Five More Minutes','Title')
line(3,9,'KOTA KINABALU   /   SABAH','Small')
for a,b,s in [
(11,15,'Rocky knew exactly where our walk ended.'),
(16,20,'The last post on the jetty.'),
(21,25,'He’d race me all the way there.'),
(26,30,'Then pretend he’d never heard his name.'),
(31,35,'One Chinese New Year, I dropped an ang pao.'),
(36,40,'An empty one, luckily.'),
(44,49,'“Rocky. Give.”'),
(51,55,'He had a counteroffer.'),
(56,60,'“Another five minutes?”'),
(63,69,'That was the first time my dog bribed me.'),
(73,79,'I took the bribe.'),
(82,88,'By March, the corners were soft.'),
(92,98,'By June, I’d taped it back together twice.'),
(102,108,'Mum asked why I didn’t just get a new one.'),
(112,118,'I did. He wouldn’t touch it.'),
(121,126,'Rocky turned eleven this year.'),
(131,136,'One evening, I got to the last post first.'),
(141,146,'I called his name.'),
(147,150,'Just once.'),
(153,159,'He was ready to go home.'),
(162,167,'I’d kept it in my wallet.'),
(171,176,'Behind my driving licence.'),
(181,186,'“Rocky?”'),
(191,197,'“Can I have five more minutes?”'),
(201,206,'He took his time.'),
(212,218,'Fair enough. I always had.'),
(222,229,'In five minutes, we made it one post back.'),
(231,237,'Then we stayed for the boats.')]:
 line(a,b,s)
Path('story.ass').write_text(text)
