; ============================================================
; Fan Template
; Displays fan RPM with optional temperature on hover
;
; REQUIRED VARIABLES:
;   fanRpmRegValue     - HWiNFO64 registry value for RPM display (e.g., "Value7", "Value8")
;   fanRpmRawRegValue  - HWiNFO64 raw registry value for RPM calculations (e.g., "ValueRaw7", "ValueRaw8")
;                        Find values by running: reg query HKEY_CURRENT_USER\SOFTWARE\HWiNFO64\VSB
;   fanLabel           - Display label for the fan (shown in subtext)
;   fanMaxRpm          - Maximum RPM for percentage calculation (e.g., 2500)
;   gaugeSlot          - Row on the config tool's sensors page (SLOTS in Sensors.lua);
;                        a gauge without a sensor opens it on click
;
; OPTIONAL VARIABLES:
;   fanTempRegValue - HWiNFO64 registry value for temperature (if showing temp on hover)
;
; USAGE:
;   1. Set required variables before including this template
;   2. Include appearance file (e.g., @include2=#@#Apparence\fan.txt)
;   3. Include this template: @include6="#@#Templates\fanTemplate.inc"
;
; ERROR HANDLING:
;   - Handles missing/invalid registry values with Substitute
;   - Displays "N/A" for unavailable sensors
;   - Peaks come from peakTemplate.inc (right-click resets)
;   - Yellow / red from fanWarn / fanAlert % of fanMaxRpm (Settings.txt)
; ============================================================

[mRpm]
Measure=Registry
; HWiNFO refreshes its sensors about every 2 s, so reading faster only repeats values
UpdateDivider=2
RegHKey=HKEY_CURRENT_USER
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=#fanRpmRawRegValue#
; NOTE: Uses raw value (ValueRaw7, etc.) for numeric calculations without commas or "RPM" text
; Track peak values automatically
MinValue=0
MaxValue=5000

[mRpmDisplay]
Measure=Registry
; HWiNFO refreshes its sensors about every 2 s, so reading faster only repeats values
UpdateDivider=2
RegHKey=HKEY_CURRENT_USER
RegKey=SOFTWARE\HWiNFO64\VSB
RegValue=#fanRpmRegValue#
; This measure is for display only - shows "N/A" for invalid values
RegExpSubstitute=1
Substitute="^(0|-1|Unknown)?$":"N/A"

[mPercent]
Measure=Calc
; Calculate percentage: RPM / MaxRPM
; Roundline meter expects values 0-1 (as a fraction, like temp and network templates)
Formula=mRpm/#fanMaxRpm#
DynamicVariables=1
; Included here, not under [Variables]: Rainmeter inserts the measures after this
; section, and the check has to run after the sensor is read
@include8="#@#Templates\noSensorTemplate.inc"

[Variables]
peakSource=mRpm
; Ring (ringTemplate.inc)
fxSource=mPercent
fxMax=1
fxLevels=1
; Own levels (% of fanMaxRpm, Settings.txt): a busy fan isn't a fault
fxWarn=#fanWarn#
fxAlert=#fanAlert#
noSensorSource=mRpmDisplay
noSensorLabel=#fanLabel#
@include7="#@#Templates\peakTemplate.inc"

@include5="#@#Templates\ringTemplate.inc"

[divider]
Meter=IMAGE
MeterStyle=dividerStyle | dividerCommon

[mainText]
Meter=STRING
MeterStyle=mainTextStyle | mainTextCommon
MeasureName=mRpmDisplay
ClipStringW=(#radius#*4)
ClipStringH=(#radius#*1.6)
ClipString=1
Text="%1"
ToolTipText="Current: %1#CRLF#Min: [mPeakMin:0] RPM | Max: [mPeakMax:0] RPM#CRLF#Right-click to reset peaks"
RightMouseUpAction=#peakResetAction#
LeftMouseUpAction=#noSensorClick#
DynamicVariables=1

[subText]
Meter=STRING
MeterStyle=subTextStyle | subTextCommon
ClipString=2
ClipStringW=(#radius#*4)
Text=#fanLabel#

[Icon]
Meter=Image
MeterStyle=iconStyle
ImageName=icon.png
ImageTint=#colorIcon#
