// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later

namespace receivers
{
struct Overloaded
{
	void integer_path() {}
	void double_path() {}
	void work(int) { integer_path(); work(1.5); }
	void work(double) { double_path(); }
};

struct OverloadCaller
{
	void run(Overloaded &worker) { worker.work(1.5); worker.work(1); }
};

struct VirtualBase
{
	void wrong_base() {}
	void right_base() {}
	virtual void work(int) { wrong_base(); }
	virtual void work(double) { right_base(); }
};

struct VirtualDerived : VirtualBase
{
	void wrong_derived() {}
	void right_derived() {}
	void work(int) override { wrong_derived(); }
	void work(double) override { right_derived(); }
};

struct VirtualCaller
{
	void run(VirtualBase *worker) { worker->work(1.5); }
};

// <>->no descend function
struct Closed
{
	void hidden_direct() {}
	void hidden_virtual() {}
	void work() { hidden_direct(); }
	virtual void dispatch() { hidden_virtual(); }
};

struct Open : Closed
{
	void visible_virtual() {}
	void dispatch() override { visible_virtual(); }
};

struct DescentCaller
{
	void run(Closed &direct, Closed *dynamic) { direct.work(); dynamic->dispatch(); }
};

struct Lambdas
{
	void run()
	{
		auto first = [] {};
		auto second = [] {};
		first(); second(); first();
		struct Local
		{
			Local() {}
			void touch() {}
			~Local() {}
		};
		auto *local = new Local;
		local->touch();
		delete local;
	}
};

void value_template_path() {}
void pointer_template_path() {}
template<class T> void choose(T) { value_template_path(); }
template<class T> void choose(T *) { pointer_template_path(); }

struct TemplateCaller
{
	void run(int *value) { choose(value); choose(1); }
};
}

// Minimal library stand-ins keep namespace filtering tests independent of installed STL headers.
namespace receivers
{
int argument();
void library_body_marker();
}

namespace std
{
struct Number { void member(); };
int free_call(int) { receivers::library_body_marker(); return 0; }
int operator+(const Number &, const Number &);
inline namespace __1
{
struct InlineNumber { void member(); };
int inline_call(int) { receivers::library_body_marker(); return 0; }
int operator-(const InlineNumber &, const InlineNumber &);
}
}

namespace stdx
{
struct Number {};
int free_call();
int operator+(const Number &, const Number &);
}

namespace receivers
{
struct MixedPseudoCaller
{
	void run(std::Number &a, std::Number &b, std::InlineNumber &c, std::InlineNumber &d,
	  stdx::Number &userA, stdx::Number &userB)
	{
		std::free_call(argument());
		std::inline_call(0);
		a + b;
		c - d;
		std::operator+(a, b); // An explicitly called non-member operator uses the utility endpoint.
		a.member();
		c.member();
		stdx::free_call();
		userA + userB;
	}
};

struct StandardOnlyCaller
{
	void run(std::Number &a, std::Number &b)
	{
		std::free_call(0);
		a + b;
	}
};

struct SharedRoot
{
	void root_path() {}
	virtual void dispatch() { root_path(); }
};

struct SharedLeft : virtual SharedRoot {};

struct SharedRight : virtual SharedRoot
{
	void shared_path() {}
	void dispatch() override { shared_path(); }
};

struct VirtualDiamond : SharedLeft, SharedRight {};

struct VirtualDiamondCaller
{
	void run(VirtualDiamond &object)
	{
		static_cast<SharedLeft &>(object).dispatch();
	}
};

struct RepeatedRoot
{
	void root_path() {}
	virtual void dispatch() { root_path(); }
};

struct RepeatedLeft : RepeatedRoot {};

struct RepeatedRight : RepeatedRoot
{
	void right_path() {}
	void dispatch() override { right_path(); }
};

struct NonVirtualDiamond : RepeatedRight, RepeatedLeft {};

struct NonVirtualDiamondCaller
{
	void run(NonVirtualDiamond &object)
	{
		static_cast<RepeatedLeft &>(object).dispatch();
	}
};

struct PureDeclaration
{
	void qualified_path() {}
	virtual void dispatch() = 0;
};

inline void PureDeclaration::dispatch() { qualified_path(); }

struct Qualifier : PureDeclaration {};

struct UnresolvedDispatchCaller
{
	void run(Qualifier &object)
	{
		object.dispatch();
		object.Qualifier::dispatch();
	}
};

}
