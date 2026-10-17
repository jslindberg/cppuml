// Copyright (C) 2026 Jon S. Lindberg
// SPDX-License-Identifier: LGPL-3.0-or-later
namespace expressions
{
struct Receiver
{
	constexpr int value(int n = 1) const { return n; }
	constexpr bool operator<(int n) const { return n > 0; }
};
template <typename T> struct ReceiverTemplate
{
	int value(int n) const { return n; }
};
template <int N> struct Sized {};
using ReceiverAlias = Receiver;
template <typename T> struct Dependent
{
	Sized<T{}.value()> sized;
	Sized<Receiver{}.value(sizeof(T))> nested;
	int dependent = T{}.value();
};
struct Sample
{
	unsigned width : Receiver{}.value(3);
	unsigned otherWidth : 2;
	unsigned ordinary;
	int initial = Receiver{}.value(Receiver{}.value(2));
	int aliasInitial = ReceiverAlias{}.value();
	int identical = 7;
	void defaults(int n = Receiver{}.value(Receiver{}.value(2)));
	void run()
	{
		Receiver receiver;
		ReceiverTemplate<int> templated;
		if (receiver.value(receiver.value(2))) ordinary = 1;
		else ordinary = 2;
		while (receiver.value(0)) ordinary = 3;
		do { ordinary = 4; } while (receiver.value(0));
		for (int i = 0; receiver.value(i); ++i) ordinary = 5;
		switch (receiver.value()) { case 1: ordinary = 6; break; default: break; }
		if (templated.value(receiver.value()) && receiver < 2) ordinary = 7;
	}
};
}
