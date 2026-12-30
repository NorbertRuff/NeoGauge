; ============================================================
; Disk Template
; Displays disk usage percentage with free/total space information
;
; REQUIRED VARIABLES:
;   diskDrive              - Drive letter (e.g., "C", "D") without colon
;   diskUpdateDivider      - Update frequency for used/free space (recommended: 5-10)
;   diskIgnoreRemovable    - Ignore removable drives: 0=no, 1=yes
;   diskTotalUpdateDivider - Update frequency for total space (recommended: 30-60, changes rarely)
;   diskLabelUpdateDivider - Update frequency for disk label (recommended: 60+, changes rarely)
;   diskTypeUpdateDivider  - Update frequency for disk type (recommended: 60+, changes rarely)
;
; USAGE:
;   1. Set required variables before including this template
;   2. Include appearance file (e.g., @include2=#@#Apparence\disk.txt)
;   3. Include this template: @include6="#@#Templates\diskTemplate.inc"
;
; UPDATE FREQUENCY GUIDELINES:
;   - Used/Free space: UpdateDivider=5-10 (changes moderately)
;   - Total space: UpdateDivider=30-60 (changes rarely, only on resize)
;   - Label/Type: UpdateDivider=60+ (changes only when drive changes)
;
; ERROR HANDLING:
;   - Handles removable drives gracefully
;   - Shows "removed" when drive is disconnected
; ============================================================

[mUsedDisk]
Measure=FreeDiskSpace
Drive=#diskDrive#:
IgnoreRemovable=#diskIgnoreRemovable#
UpdateDivider=#diskUpdateDivider#
InvertMeasure=1

[mFreeDisk]
Measure=FreeDiskSpace
Drive=#diskDrive#:
IgnoreRemovable=#diskIgnoreRemovable#
UpdateDivider=#diskUpdateDivider#

[mTotalDisk]
Measure=FreeDiskSpace
Drive=#diskDrive#:
IgnoreRemovable=#diskIgnoreRemovable#
UpdateDivider=#diskTotalUpdateDivider#
Total=1

[mDiskPercent]
Measure=Calc
Formula=(mUsedDisk / Max(mTotalDisk, 1)) * 100
; This calculates the actual percentage from bytes
; Track peak values automatically
MinValue=0
MaxValue=100

[mDiskLabel]
Measure=FreeDiskSpace
Drive=#diskDrive#:
IgnoreRemovable=0
UpdateDivider=#diskLabelUpdateDivider#
Label=1

[mDiskType]
Measure=FreeDiskSpace
Drive=#diskDrive#:
IgnoreRemovable=0
UpdateDivider=#diskTypeUpdateDivider#
Type=1
; 0 = error, 1 = no such drive, 3 and up = a drive. No parentheses in the text:
; !SetVariable would take it for a formula
IfCondition=mDiskType < 2
IfTrueAction=[!SetVariable "textA" "removed"][!SetVariable "textB" "removed"]
IfFalseAction=[!SetVariable "textA" "%1B free"][!SetVariable "textB" "%2B total"]

[Variables]
peakSource=mDiskPercent
; Ring (ringTemplate.inc)
fxSource=mDiskPercent
fxMax=100
fxLevels=1
@include7="#@#Templates\peakTemplate.inc"

@include5="#@#Templates\ringTemplate.inc"

[divider]
Meter=IMAGE
MeterStyle=dividerStyle | dividerCommon

[mainText]
Meter=STRING
MeterStyle=mainTextStyle | mainTextCommon
MeasureName=mDiskPercent
MeasureName2=mDiskLabel
Text="#diskDrive#:\ %1%"
LeftMouseUpAction=["#diskDrive#:"]
ToolTipText="%2 (#diskDrive#:)#CRLF#Used: %1%#CRLF#Min: [mPeakMin:1]% | Max: [mPeakMax:1]%#CRLF#Right-click to reset peaks"
RightMouseUpAction=#peakResetAction#
DynamicVariables=1

[subText]
Meter=STRING
MeterStyle=subTextStyle | subTextCommon
MeasureName=mFreeDisk
MeasureName2=mTotalDisk
Text=#textA#
AutoScale=1
DynamicVariables=1

; icon (from disk.txt) picks @Resources\Icons\disk-<icon>.png
[Icon]
Meter=Image
MeterStyle=iconStyle
ImageName=#@#Icons\disk-#icon#.png
ImageTint=#colorIcon#
