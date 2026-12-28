Changes for QuantLib 1.45
=========================

The new time units `BusinessDays` and `CalendarDays` (`BD` and `CD` in strings
such as `2BD`) replace `Days`, which means business days in `Calendar::advance`
but calendar days when added to a `Date`.  Operations whose result would be
ambiguous now throw instead of picking a meaning.

Code still using `Days` gives the same results as before or throws, with the
exceptions marked as silent below:

- Mixing `Days` with the new units throws if the result depends on what `Days`
  means.  In particular, overnight indexes now have a tenor of
  `1*BusinessDays`, so `index->tenor() == 1*Days` throws.
- Silent: comparing units can't throw, so `index->tenor().units() == Days` is
  now `false` for overnight indexes, and so is `Period().units() == Days`.
- Silent: `1*Weeks/7` is now `1*CalendarDays`, and thus no longer a business day
  when passed to `Calendar::advance`.
- Silent: a schedule using the tenor of an overnight index no longer contains
  holidays if its convention is `Unadjusted`.  With other conventions the dates
  are the same, but if the start or end date is a holiday the first or last
  period might be flagged as irregular, or no longer be.
- `BusinessDays` can't be added to a `Date` and therefore can't be used as the
  tenor of a swap.  With an overnight index, the same goes for `CapHelper` when
  excluding the first caplet.  Likewise, `FraRateHelper` throws if the period to
  start is in days or weeks, and `MakeMultipleResetsSwap` needs a fixed-leg
  frequency.
- Comparisons between `BusinessDays` and longer units take weekends into
  account, but not holidays.
- `PeriodParser` rejects strings such as `2XD`, which it used to read as `2D`.

The following features are deprecated and will be removed in a future release
(probably release 1.50):

- The `Days` element of the `TimeUnit` enumeration; use `BusinessDays` or
  `CalendarDays`.  The string `2D` is still parsed as `2*Days`.
- The `JointStochasticProcess` class; for Heston-Hull-White models, see
  `HybridHestonHullWhiteProcess`; otherwise, implement a purpose-built
  `StochasticProcess`.

Changes for QuantLib 1.44
=========================

Equity total return swaps now support periodic equity payments at a frequency independent of the funding leg; the default remains settlement at maturity.

As announced, it is no longer possible to choose the Boost implementation of `any` and `optional`. Only the `std` implementation can be used.

Features deprecated in release 1.39 were removed in this release; see <https://github.com/lballabio/QuantLib/pull/2659> for a full list.

A number of features were deprecated in this release and will be removed in a future release (probably release 1.49):

- The `ext::any` and `ext::any_cast` aliases; use `std::any` and `std::any_cast`.
- The `ext::optional` and `ext::nullopt` aliases; use `std::optional` and `std::nullopt`.
- The constructor of `MakeCapFloor` taking a strike and/or a forward start; use the other constructor plus the `withStrike` and/or `withForwardStart` methods.
- The constructors of `MakeCms` taking a spread and/or a forward start; use the other constructor plus the `withIborSpread` and/or `withForwardStart` methods.
- The constructors of `MakeOIS` taking a fixed rate and/or a forward start; use the other constructor plus the `withFixedRate` and/or `withForwardStart` methods.
- The constructors of `MakeVanillaSwap` taking a fixed rate and/or a forward start; use the other constructor plus the `withFixedRate` and/or `withForwardStart` methods.
- The constructors of `InverseCumulativeStudent` taking an accuracy and/or a number of iterations, now unused; use the other constructor.
- The unused `nominalTermStructure_` data member of `ZeroCouponInflationSwapHelper`.
- The `Italy::Exchange` element of the `Italy::Market` enumeration; the exchange follows the TARGET calendar.
- The `QL_DEPRECATED` macro; use `[[deprecated("message")]]` and suggest an alternative in the message.

We were still able to test this release with Visual C++ 2017.  Due to limitations of our available CI environments, this might not be the case for future releases.

Finally, in a couple of release we will be changing the default of the` QL_NULL_AS_FUNCTIONS` macro from undefined to defined.


Full list of pull requests
--------------------------

All the pull requests merged in this release are listed on its release page at <https://github.com/lballabio/QuantLib/releases/tag/v1.44>.  The same page also provides the full list of commits since the previous release.
