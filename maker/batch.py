import json
from random import Random
P=dict(  # top, mid, low, horizon, nearest-land colour
night=[(7,10,28),(14,22,50),(26,38,72),(40,56,94),(4,7,16)],
predawn=[(24,34,74),(58,62,112),(146,104,134),(206,140,136),(11,15,30)],
sunrise=[(52,88,138),(120,128,166),(244,172,128),(255,216,156),(22,28,42)],
red=[(38,28,74),(112,54,96),(222,106,88),(255,184,112),(34,16,34)],
dusk=[(20,20,56),(62,46,100),(140,84,130),(222,142,142),(16,14,36)],
day=[(30,78,128),(62,114,158),(130,170,192),(206,222,220),(20,48,52)],
storm=[(30,38,50),(52,64,78),(86,100,112),(126,138,146),(16,24,30)],
teal=[(4,16,32),(9,36,58),(22,68,88),(58,112,120),(3,12,20)],
golden=[(66,66,96),(140,100,102),(230,156,94),(255,214,140),(46,30,28)],
winter=[(50,70,104),(88,112,146),(150,170,194),(214,220,230),(34,46,66)],
mist=[(34,62,76),(74,106,112),(152,170,152),(228,220,184),(14,34,36)],
rose=[(58,48,92),(138,84,120),(238,152,148),(255,210,182),(30,22,44)])
def lay(kind,base,amp,freq,depth,fog=.5,fogh=200,par=3,extra=0,c=None):
    return [kind,base,amp,freq,depth,fog,fogh,par,extra,1 if c else 0,*(c[0] if c else (0,0,0)),*(c[1] if c else (0,0,0))]
mount=[lay(1,1200,330,430,.25,.55,260,2),lay(1,1270,250,330,.5,.45,210,4),lay(2,1345,40,240,.95,0,1,8,95)]
sea=[lay(0,1178,70,420,.35,.4,90,1.5)]
pines=[lay(2,1130,190,460,.15,.6,230,1.5,60),lay(2,1260,190,400,.38,.55,240,3,95),lay(2,1430,200,430,.62,.45,270,5,150),lay(2,1720,230,520,1,0,1,9,250)]
dunes=[lay(3,1180,170,250,.15,.4,260,1.5),lay(3,1330,220,330,.38,.3,300,3),lay(3,1540,260,430,.62,.15,400,5),lay(3,1840,300,560,.9,0,1,9)]
mesa=[lay(5,1200,260,300,.22,.5,230,1.5),lay(5,1320,240,380,.48,.35,260,3),lay(0,1560,140,420,.75,.1,300,6),lay(4,1790,110,500,1,0,1,10,60)]
hill=[lay(0,1180,150,420,.18,.5,230,1.5),lay(2,1290,120,380,.4,.45,220,3,46),lay(0,1500,150,1100,.72,0,1,0),lay(4,1800,90,600,1,0,1,4,80)]
field=[lay(0,1190,130,420,.18,.5,230,1.5),lay(2,1270,70,330,.42,.35,200,3,50),lay(4,1430,60,500,.55,.0,1,4,60),lay(4,1600,60,500,.75,0,1,6,100),lay(4,1830,60,500,1,0,1,10,190)]
SN=((120,140,172),(196,208,226));snow=[lay(1,1210,380,420,.3,.5,280,1.5,70),lay(2,1330,120,380,.6,.35,200,3,80),lay(0,1480,130,520,0,0,1,5,0,((104,124,158),(170,186,210))),lay(0,1760,150,640,0,0,1,8,0,((136,154,184),(206,216,232)))]
sun=lambda x,a,b,g=1,r=46:(1,x,a,b,r,g)
moon=lambda x,y,g=.8:(2,x,y,y-24,50,g)
none=(0,0,0,0,1,0)
def V(id,slug,lines,cap,a,b,layers,cel,hz=1180,stars=(0,0),cloud=(.5,.8),aur=0,water=None,rip=1,pt=0,pr=(0,0),birds=0,obj=0,olay=-1,x=(540,540),y=0,s=(1,1),emi=0,bob=0,beam=0,tune=0):
    return dict(id=id,slug=slug,lines=lines,cap=cap,a=a,b=b,layers=layers,cel=cel,hz=hz,stars=stars,cloud=cloud,aur=aur,water=water or 1920,rip=rip,pt=pt,pr=pr,birds=birds,obj=obj,olay=olay,x=x,y=y,s=s,emi=emi,bob=bob,beam=beam,tune=tune)
seaw=dict(water=1180,rip=2.6)
VIDS=[
V(2,"leave-the-harbor",["You don’t need\nto feel ready.","You just need\nto leave\nthe harbor.","The first mile\nis always\nthe loudest.","Then you find\nyour rhythm.","Start before\nyou’re ready."],"Ready is a feeling. Starting is a choice. ⛵ #motivation #confidence #mindset #startnow","predawn","sunrise",sea,sun(700,1210,1010),**seaw,obj=4,x=(300,520),y=1204,s=(.8,.8),bob=1,birds=4),
V(3,"plant-it-anyway",["Small savings\nlook like\nnothing.","Ten dollars\ntoday.","Ten more\nnext week.","Nobody notices\na seed, either.","Plant it\nanyway."],"Small and steady still grows. 🌱 #moneymindset #saving #motivation #habits","mist","day",hill,sun(850,330,290,.45,38),obj=2,olay=2,x=(430,430),y=6,s=(.10,.95),birds=3,tune=1),
V(4,"pick-it-up-tomorrow",["You missed\na day.\nSo what?","One day off\nis a rest.","Quitting is\na different\ndecision.","The path is\nstill there.","Pick it up\ntomorrow."],"One missed day doesn’t undo the work. 🏜️ #discipline #habits #motivation #consistency","golden","red",dunes,sun(360,960,1080,1,52),tune=2),
V(5,"ten-honest-minutes",["Monday doesn’t\nneed a new you.","It needs ten\nhonest minutes.","Do the first\nsmall thing.","Then the\nnext one.","That’s the\nwhole secret."],"Ten honest minutes. That’s the plan. 🌲 #mondaymotivation #discipline #habits #focus","teal","mist",pines,none,stars=(.5,0),birds=5,tune=3),
V(6,"rain-ends",["Bad day?\nKeep walking.","Rain feels\npermanent while\nit’s falling.","It never is.","You’ve made it\nthrough hard\ndays before.","You’ll make it\nthrough this one."],"Rain always feels permanent while it’s falling. 🌧️ #mindset #keepgoing #motivation #resilience","storm","sunrise",pines,sun(700,1180,1000,.8),pt=1,pr=(1,0),cloud=(.9,.6),tune=1),
V(7,"light-still-on",["Your job title\nisn’t your\nceiling.","Learn one skill\nafter work.","An hour\na night.","Nobody sees\nthe light on.","One day they’ll\nask how you\ngot here."],"An hour a night adds up. 💡 #careergrowth #learnsomethingnew #motivation #discipline","dusk","night",sea,none,**seaw,stars=(.2,1),obj=3,x=(330,330),y=1186,s=(1.0,1.0),emi=1,beam=1,tune=2),
V(8,"ask-anyway",["Ask for\nthe raise.","Write down\nwhat you did.","Say the number\nout loud.","The worst they\ncan say is “no.”","Ask anyway."],"Your work should come with receipts. Ask. 💼 #careeradvice #confidence #motivation #worklife","predawn","golden",mesa,sun(560,1150,900),tune=3),
V(9,"motivation-melts",["Motivation\nmelts.","It shows up late\nand leaves early.","Discipline\nwalks through\nthe snow.","Same time.\nSame step.","Be the one who\nstill shows up."],"Same time. Same step. ❄️ #discipline #consistency #motivation #winterarc","storm","winter",snow,none,pt=2,pr=(1,.8),cloud=(.7,.3),tune=0),
V(10,"bigger-sky",["Stop shrinking\nto fit.","You were never\ntoo much.","Some rooms are\njust too small.","Find a\nbigger sky."],"Some rooms are just too small for you. 🌌 #confidence #selfworth #mindset #motivation","night","teal",mount,none,water=1350,stars=(1,.8),aur=1,cloud=(0,0),tune=2),
V(11,"keep-writing",["Compare less.","You’re seeing\ntheir chapter\ntwenty.","You’re on\nchapter three.","Keep writing."],"Don’t compare your chapter three to their chapter twenty. 📖 #mindset #confidence #motivation #selfgrowth","dusk","rose",sea,sun(400,1200,985,.9,56),**seaw,birds=8,tune=3),
V(12,"broke-is-a-season",["Broke is\na season.","It isn’t\nyour name.","Track it.\nTrim it.\nLearn from it.","Fields look empty\nbefore harvest.","Keep working\nthe ground."],"A season, not a name. 🌾 #moneymindset #budgeting #motivation #keepgoing","mist","golden",field,sun(760,900,960,.9,50),birds=4,tune=1),
V(13,"rest-is-part-of-it",["You did enough\ntoday.","Rest isn’t the\nopposite of\ndiscipline.","It’s part of it.","Put the phone\ndown.","Tomorrow needs\nyou awake."],"Rest is part of the work. Goodnight. 🏕️ #rest #discipline #selfcare #motivation","dusk","night",[mount[0],mount[1],lay(2,1400,70,300,.8,.1,200,3,110),lay(0,1660,70,900,1,0,1,0)],moon(800,300,.6),stars=(.4,1),obj=5,olay=3,x=(540,540),y=8,s=(1.25,1.25),emi=1,tune=0),
V(14,"finish-gently",["Last day\nof the year.","Don’t grade\nyourself\ntoo hard.","Some of your\nbest work\ndidn’t show.","It’s still\nin you.","Finish gently."],"Finish the year gently. 🌄 #newyearseve #reflection #mindset #motivation","predawn","rose",pines,sun(380,1160,960,.8),birds=5,tune=2),
V(15,"take-the-wheel",["Nobody is coming\nto plan\nyour career.","That’s the\ngood news.","You get to pick\nthe direction.","Small turns,\nmade early,\ngo far.","Take the wheel."],"You get to pick the direction. 🧭 #careergrowth #motivation #goals #mindset","mist","day",sea,sun(230,335,290,.45,38),**seaw,obj=4,x=(860,600),y=1212,s=(1.0,1.0),bob=1,birds=5,tune=1),
V(16,"walk-in-lighter",["Leave it in\nthis year.","The apology\nyou never got.","The plan that\ndidn’t work.","The voice that\nsaid you couldn’t.","Walk in lighter."],"What are you leaving behind tonight? ✨ #newyearseve #lettinggo #mindset #newyear","dusk","night",[mount[0],mount[1],lay(2,1345,40,240,.95,0,1,0,95)],moon(300,300),water=1350,pt=2,pr=(.7,.7),stars=(.3,.6),obj=1,x=(700,700),y=1344,s=(1.0,1.0),emi=1,tune=3),
V(17,"day-one",["Day one.","You don’t need\ntwelve goals.","Pick one.","Make it small\nenough to do\ntoday.","Then do it\nagain tomorrow."],"One goal. Small enough for today. 🌅 #newyear #dayone #goals #motivation","night","sunrise",mount,sun(420,1220,900,1.1,56),water=1350,stars=(1,0),birds=6,tune=0),
V(18,"messy-action",["Skip the\nperfect plan.","Perfect plans\nlive in drawers.","Messy action\ngrows roots.","Water it daily.","Watch what\nhappens."],"Messy action beats a perfect plan. 🌸 #discipline #takeaction #newyear #habits","rose","sunrise",hill,sun(260,1060,930,.8),obj=2,olay=2,x=(620,620),y=6,s=(.35,1.0),pt=5,pr=(0,1),tune=1),
V(19,"pay-yourself-first",["Pay yourself\nfirst.","Even if it’s\nfive dollars.","It was never\nabout the five.","It’s about being\nsomeone who\ndoes it.","Start tonight."],"It was never about the five dollars. 🌙 #moneymindset #savings #habits #newyear","dusk","night",dunes,moon(720,330,1),stars=(.3,1),cloud=(.2,.2),tune=2),
V(20,"day-two",["Day two\nis harder.","The excitement\nis gone.","Good.","Now it’s\njust you.","This is where\nit starts\nto count."],"Day two is where it starts to count. 🔥 #discipline #newyear #consistency #motivation","dusk","red",mesa,sun(330,1180,930,1,54),birds=6,tune=3),
V(21,"send-it-again",["They said no.","That’s one answer\nfrom one person.","Fix what’s\nworth fixing.","Then send it\nagain."],"One no is one answer. Send it again. 📬 #career #resilience #motivation #confidence","storm","day",sea,sun(800,330,285,.35,38),**seaw,pt=1,pr=(1,0),cloud=(.9,.6),obj=3,x=(300,300),y=1186,s=(1.0,1.0),emi=.7,beam=0,birds=0,tune=0),
V(22,"proud-quietly",["Be proud,\nquietly.","You’re calmer\nthan you were.","Kinder to\nyourself, too.","Nobody clapped.\nIt still counts.","Goodnight.\nWell done."],"Quiet progress still counts. 🌙 #selfgrowth #confidence #mindset #goodnight","dusk","teal",field,moon(300,320,.8),stars=(.4,.9),pt=3,pr=(.6,1),tune=1)]
