; ============================================================
; No-sensor check (included by tempTemplate and fanTemplate)
;
; When HWiNFO reports no value under the gauge's registry name, the Registry
; measure reads a bare "0" (a real value always has a unit, even "0 RPM"), and
; its Substitute turns that into "N/A", which the main text shows.
; The sub text then says "no sensor", and a left-click opens the config
; tool's sensors page with this gauge selected.
;
; REQUIRED VARIABLES:
;   noSensorSource - Registry measure the main text shows
;   noSensorLabel  - The normal sub text
;   gaugeSlot      - This gauge's row on the sensors page (SLOTS in Sensors.lua)
; ============================================================

[Variables]
openSensors=[!WriteKeyValue Variables page sensors "#@#ConfigState.inc"][!WriteKeyValue Variables sensorSlot #gaugeSlot# "#@#ConfigState.inc"][!ActivateConfig "#ROOTCONFIG#" "Config.ini"][!Refresh "#ROOTCONFIG#"]
; mainText's left-click: nothing, or #openSensors# while there's no sensor
noSensorClick=

; IfMatch on the Registry measure itself never sees the missing value, but a
; String measure copying it does (tested)
[mNoSensor]
Measure=String
String=[#noSensorSource#]
DynamicVariables=1
UpdateDivider=2
IfMatch=^(0|N/A)?$
IfMatchAction=[!SetVariable noSensorClick """#openSensors#"""][!SetOption subText Text "no sensor: pick one"][!UpdateMeter mainText][!UpdateMeter subText][!Redraw]
IfNotMatchAction=[!SetVariable noSensorClick ""][!SetOption subText Text "#noSensorLabel#"][!UpdateMeter mainText][!UpdateMeter subText][!Redraw]
