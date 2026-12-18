from pathlib import Path
base=12.621
beat=60/124
def down(n):
 return base+n*beat
lines=[]
def cue(start,end,txt):
 assert not lines or lines[-1][1]<=start+.0001,(lines[-1],start)
 lines.append((start,end,txt))
cue(.96,4.73,'哎呀　哎呀')
cue(4.73,8.72,'小镇里的花呀')
def verse(b,v1,v2,v3):
 d=down(b)
 cue(d-.18,d+6.38,v1)
 cue(d+6.64,d+9.84,v2)
 cue(d+10.02,d+14.16,v3)
def bridge(b,second=False):
 d=down(b)
 cue(d-1.04,d+2.63,'那场火')
 cue(d+2.70,d+8.77,'烧出不坏的　那尊是我' if second else '烧出人心的　道道沟壑')
 cue(d+9.43,d+12.37,'花')
 cue(d+12.4,d+(19.15 if second else 18.22),'就在火海里　灿烂开着' if second else '就在火海里　摇曳开着')
def chorus(b,last=False):
 for i,words in enumerate(['小镇里的花呀','艳丽又娇美呀','流云开一朵' if last else '总也寻不得']):
  d=down(b+16*i)
  cue(d-.12,d+3.73,'哎呀　哎呀')
  cue(d+3.73,d+(7.15 if i==2 else 7.53),words)
 d=down(b+48)
 cue(d-.45,d+3.38,'哟诶嘿哟')
 cue(d+3.42,d+7.46,'哟诶嘿哟')
verse(32,'山　请你慢些走向我呀','跨过河流','别惊醒了渔人')
verse(64,'风　将云卷成几张幡呀','那飞鸟就','衔来天边黄昏')
verse(128,'海　盛不下这一弯月呀','溢出眉头','回首满是风尘')
verse(160,'火　烧着星辰熄不灭呀','万丈高楼','藏着烂漫天真')
bridge(192)
chorus(232)
verse(328,'话　就在嘴里边跌宕呀','说出来就','化作陡峭山河')
cue(186.61,193.13,'心　隔着几重那由他呀')
cue(193.37,196.01,'我悲喜都')
cue(196.06,198.29,'只换来这场')
cue(198.29,208.33,'无声的野火')
bridge(424,True)
chorus(464)
chorus(528,True)
def tc(t):
 m,ms=divmod(round(t*1000),60000)
 s,z=divmod(ms,1000)
 return f'00:{m:02}:{s:02},{z:03}'
src=''.join(f'{n}\n{tc(a)} --> {tc(b)}\n{txt}\n\n' for n,(a,b,txt) in enumerate(lines,1))
Path('小镇里的花.srt').write_text(src,encoding='utf-8-sig')
print(len(lines))
