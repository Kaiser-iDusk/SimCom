f(int): fib(int a) ->
	if a <= 1->
		if a < 0 ->
			return 0
		end
		return a
	end

	return fib(a-1) + fib(a-2)
end

f(int): main()->
	print(fib(6))
	return 0
end
