-- How far through the current minute, hour, half day, day, week, month or year
-- (timeRoundline 0-6 in Settings.txt) the local time is, 0-100

function Initialize()
	unit = tonumber(SKIN:GetVariable('timeRoundline', 1))
	if not unit or unit > 6 or unit < 0 then
		print('invalid time skin roundline setting')
		unit = 1
	end
end

function Update()
	return progress(unit, os.date('*t'))
end

function progress(unit, t)
	local sec = t.hour * 3600 + t.min * 60 + t.sec
	if unit == 0 then
		return t.sec / 60 * 100
	elseif unit == 1 then
		return (sec % 3600) / 3600 * 100
	elseif unit == 2 then
		return (sec % 43200) / 43200 * 100
	elseif unit == 3 then
		return sec / 86400 * 100
	elseif unit == 4 then
		-- the week starts on Monday (wday 1 is Sunday)
		return ((t.wday + 5) % 7 * 86400 + sec) / 604800 * 100
	elseif unit == 5 then
		return ((t.day - 1) * 86400 + sec) / (86400 * daysInMonth(t.year, t.month)) * 100
	else
		return ((t.yday - 1) * 86400 + sec) / (86400 * (isLeapYear(t.year) and 366 or 365)) * 100
	end
end

function daysInMonth(year, month)
	if month == 2 and isLeapYear(year) then
		return 29
	end
	return ({31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31})[month]
end

function isLeapYear(year)
	return (year % 4 == 0) and ((year % 100 ~= 0) or (year % 400 == 0))
end
