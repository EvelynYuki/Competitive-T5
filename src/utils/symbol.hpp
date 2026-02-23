#define WEAK __declspec(selectany)

template <typename T> struct base_symbol
{
	base_symbol(const std::size_t address) : address_(address) {}

	[[nodiscard]] T* get() const { return reinterpret_cast<T*>(this->address_); }

	operator T* () const { return this->get(); }

	T* operator->() const { return this->get(); }

private:
	std::size_t address_{};
};

template <typename T> struct symbol : base_symbol<T>
{
	using base_symbol<T>::base_symbol;
};

template <typename T, typename... Args>
struct symbol<T(Args...)> : base_symbol<T(Args...)>
{
	using func_type = T(Args...);
	using base_symbol<func_type>::base_symbol;

	T operator()(Args... args) const
	{
		return ((T(*)(Args...))(this->get()))(args...);
	}
};
