function Update()
	local measure = SKIN:GetMeasure('mWin7Audio'):GetValue()
	SKIN:Bang('!SetOption', 'mainText', 'Text', measure == -1 and 'muted' or 'vol ' .. measure .. '%')
	
	if measure >= 0 then
		oldValue = measure
		return measure / 100
	else
		return (oldValue or 0) / 100
	end
end -- Update

-- Click on the ring, as x/y from its center (y points down): the angle from
-- 3 o'clock, clockwise like the ring
function Angle(x, y)
	SendBang(math.atan2(y, x) % (2 * math.pi))
end -- Angle

function SendBang(rangle)
	SKIN:Bang('!CommandMeasure', 'mWin7Audio', 'SetVolume ' .. ((rangle / (2 * math.pi)) * 100))
	SKIN:Bang('!Update')
end -- SendBang