; ============================================================
; Threads grid geometry, all in thread-ring radii (#radius#)
; Include it after the appearance file and common.inc: radius (Settings.txt) needs
; size (threads.txt), and Rainmeter only resolves it one @include later
; ============================================================
[Variables]
tCols=(#threadCols# < 1 ? 4 : #threadCols#)
tPitchX=(#radius#*2.5)
tPitchY=(#radius#*3.1)
tTop=(#radius#*2.6)
tGridW=(#edging#+(#tCols#-1)*#tPitchX#+2*#radius#)
