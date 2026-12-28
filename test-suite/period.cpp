/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2007, 2014 Ferdinando Ametrano

 This file is part of QuantLib, a free-software/open-source library
 for financial quantitative analysts and developers - http://quantlib.org/

 QuantLib is free software: you can redistribute it and/or modify it
 under the terms of the QuantLib license.  You should have received a
 copy of the license along with this program; if not, please email
 <quantlib-dev@lists.sf.net>. The license is also available online at
 <https://www.quantlib.org/license.shtml>.

 This program is distributed in the hope that it will be useful, but WITHOUT
 ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 FOR A PARTICULAR PURPOSE.  See the license for more details.
*/

#include "toplevelfixture.hpp"
#include "utilities.hpp"
#include <ql/time/period.hpp>
#include <ql/utilities/dataparsers.hpp>
#include <sstream>

using namespace QuantLib;
using namespace boost::unit_test_framework;

BOOST_FIXTURE_TEST_SUITE(QuantLibTests, TopLevelFixture)

BOOST_AUTO_TEST_SUITE(PeriodTests)

BOOST_AUTO_TEST_CASE(testYearsMonthsAlgebra) {

    BOOST_TEST_MESSAGE("Testing period algebra on years/months...");

    Period OneYear(1, Years);
    Period SixMonths(6, Months);
    Period ThreeMonths(3, Months);

    Integer n = 4;
    if (OneYear/n!=ThreeMonths)
        BOOST_ERROR("division error: " << OneYear << "/" << n <<
                    " not equal to " << ThreeMonths);
    n = 2;
    if (OneYear/n!=SixMonths)
        BOOST_ERROR("division error: " << OneYear << "/" << n <<
                    " not equal to " << SixMonths);

    Period sum=ThreeMonths;
    sum+=SixMonths;
    if (sum!=Period(9, Months))
        BOOST_ERROR("sum error: " << ThreeMonths <<
                    " + " << SixMonths <<
                    " != " << Period(9, Months));

    sum+=OneYear;
    if (sum!=Period(21, Months))
        BOOST_ERROR("sum error: " << ThreeMonths <<
                    " + " << SixMonths <<
                    " + " << OneYear <<
                    " != " << Period(21, Months));

    Period TwelveMonths(12, Months);
    if (TwelveMonths.length()!=12)
        BOOST_ERROR("normalization error: TwelveMonths.length()" <<
                    " is " << TwelveMonths.length() <<
                    " instead of 12");
    if (TwelveMonths.units()!=Months)
        BOOST_ERROR("normalization error: TwelveMonths.units()" <<
                    " is " << TwelveMonths.units() <<
                    " instead of " << Months);

    Period NormalizedTwelveMonths(12, Months);
    NormalizedTwelveMonths.normalize();
    if (NormalizedTwelveMonths.length()!=1)
        BOOST_ERROR("normalization error: NormalizedTwelveMonths.length()" <<
                    " is " << NormalizedTwelveMonths.length() <<
                    " instead of 1");
    if (NormalizedTwelveMonths.units()!=Years)
        BOOST_ERROR("normalization error: NormalizedTwelveMonths.units()" <<
                    " is " << NormalizedTwelveMonths.units() <<
                    " instead of " << Years);
}

BOOST_AUTO_TEST_CASE(testWeeksDaysAlgebra) {

    BOOST_TEST_MESSAGE("Testing period algebra on weeks/days...");

    Period TwoWeeks(2, Weeks);
    Period OneWeek(1, Weeks);
    Period ThreeDays(3, CalendarDays);
    Period OneDay(1, CalendarDays);
    Period ZeroDays(0, CalendarDays);

    Integer n = 2;
    if (TwoWeeks/n!=OneWeek)
        BOOST_ERROR("division error: " << TwoWeeks << "/" << n <<
                    " not equal to " << OneWeek);
    n = 7;
    if (OneWeek/n!=OneDay)
        BOOST_ERROR("division error: " << OneWeek << "/" << n <<
                    " not equal to " << OneDay);

    Period sum=ThreeDays;
    sum+=OneDay;
    if (sum != Period(4, CalendarDays))
        BOOST_ERROR("sum error: " << ThreeDays << " + " << OneDay
                                  << " != " << Period(4, CalendarDays));

    sum+=OneWeek;
    if (sum!=Period(11, CalendarDays))
        BOOST_ERROR("sum error: " << ThreeDays <<
                    " + " << OneDay <<
                    " + " << OneWeek <<
                    " != " << Period(11, CalendarDays));

    BOOST_TEST((OneWeek + ZeroDays) == OneWeek);
    BOOST_TEST((OneWeek + 3 * OneDay) == Period(10, CalendarDays));
    BOOST_TEST((OneWeek + 7*OneDay) == TwoWeeks);

    Period SevenDays(7, CalendarDays);
    if (SevenDays.length()!=7)
        BOOST_ERROR("normalization error: SevenDays.length()" <<
                    " is " << SevenDays.length() <<
                    " instead of 7");
    if (SevenDays.units() != CalendarDays)
        BOOST_ERROR("normalization error: SevenDays.units()" << " is " << SevenDays.units()
                                                             << " instead of " << CalendarDays);
}

BOOST_AUTO_TEST_CASE(testOperators) {
    BOOST_TEST_MESSAGE("Testing period operators...");

    Period p(3, CalendarDays);
    p *= 2;
    BOOST_TEST(p == Period(6, CalendarDays));

    p -= Period(2, CalendarDays);
    BOOST_TEST(p == Period(4, CalendarDays));
}

BOOST_AUTO_TEST_CASE(testConvertToYears) {
    BOOST_TEST_MESSAGE("Testing conversion of periods to years...");

    BOOST_TEST(years(Period(0, Years)) == 0);
    BOOST_TEST(years(Period(1, Years)) == 1);
    BOOST_TEST(years(Period(5, Years)) == 5);

    const auto tol = boost::test_tools::tolerance<Real>(1e-15);
    BOOST_TEST(years(Period(1, Months)) == 1.0/12.0, tol);
    BOOST_TEST(years(Period(8, Months)) == 8.0/12.0, tol);
    BOOST_TEST(years(Period(12, Months)) == 1);
    BOOST_TEST(years(Period(18, Months)) == 1.5, tol);
}

BOOST_AUTO_TEST_CASE(testConvertToMonths) {
    BOOST_TEST_MESSAGE("Testing conversion of periods to months...");

    BOOST_TEST(months(Period(0, Months)) == 0);
    BOOST_TEST(months(Period(1, Months)) == 1);
    BOOST_TEST(months(Period(5, Months)) == 5);

    BOOST_TEST(months(Period(1, Years)) == 12);
    BOOST_TEST(months(Period(3, Years)) == 36);
}

BOOST_AUTO_TEST_CASE(testConvertToWeeks) {
    BOOST_TEST_MESSAGE("Testing conversion of periods to weeks...");

    BOOST_TEST(weeks(Period(0, Weeks)) == 0);
    BOOST_TEST(weeks(Period(1, Weeks)) == 1);
    BOOST_TEST(weeks(Period(5, Weeks)) == 5);

    const auto tol = boost::test_tools::tolerance<Real>(1e-15);
    BOOST_TEST(weeks(Period(1, CalendarDays)) == 1.0 / 7.0, tol);
    BOOST_TEST(weeks(Period(3, CalendarDays)) == 3.0 / 7.0, tol);
    BOOST_TEST(weeks(Period(11, CalendarDays)) == 11.0 / 7.0, tol);
}

BOOST_AUTO_TEST_CASE(testNormalization) {

    BOOST_TEST_MESSAGE("Testing period normalization...");

    Period test_values[] = {
        0 * CalendarDays,
        0 * Weeks,
        0 * Months,
        0 * Years,
        3 * CalendarDays,
        7 * CalendarDays,
        14 * CalendarDays,
        30 * CalendarDays,
        60 * CalendarDays,
        365 * CalendarDays,
        0 * BusinessDays,
        3 * BusinessDays,
        5 * BusinessDays,
        7 * BusinessDays,
        1 * Weeks,
        2 * Weeks,
        4 * Weeks,
        8 * Weeks,
        52 * Weeks,
        1 * Months,
        2 * Months,
        6 * Months,
        12 * Months,
        18 * Months,
        24 * Months,
        1 * Years,
        2 * Years
    };

    for (Period p1 : test_values) {
        auto n1 = p1.normalized();
        if (n1 != p1) {
            BOOST_ERROR("Normalizing " << p1 << " yields " << n1 << ", which compares different");
        }

        for (Period p2 : test_values) {
            auto n2 = p2.normalized();
            std::optional<bool> comparison;
            try {
                comparison = (p1 == p2);
            } catch (Error&) {
                ;
            }

            if (comparison && *comparison) {
                // periods which compare equal must normalize to exactly the same period
                if (n1.units() != n2.units() || n1.length() != n2.length()) {
                    BOOST_ERROR(p1 << " and " << p2 << " compare equal, but normalize to "
                                << n1 << " and " << n2 << " respectively");
                }
            }

            if (n1.units() == n2.units() && n1.length() == n2.length()) {
                // periods normalizing to exactly the same period must compare equal
                if (p1 != p2) {
                    BOOST_ERROR(p1 << " and " << p2 << " compare different, but normalize to "
                                << n1 << " and " << n2 << " respectively");
                }
            }
        }
    }

}

BOOST_AUTO_TEST_CASE(testNegativePeriodComparison) {

    BOOST_TEST_MESSAGE("Testing comparison of negative periods...");

    Period test_values[] = {
        1 * CalendarDays,   27 * CalendarDays, 28 * CalendarDays,  30 * CalendarDays,
        31 * CalendarDays,  32 * CalendarDays, 365 * CalendarDays, 366 * CalendarDays,
        367 * CalendarDays, 1 * BusinessDays,  4 * BusinessDays,   5 * BusinessDays,
        8 * BusinessDays,   20 * BusinessDays, 32 * BusinessDays,  1 * Weeks,
        4 * Weeks,          5 * Weeks,         52 * Weeks,         53 * Weeks,
        1 * Months,         2 * Months,        12 * Months,        1 * Years,
        2 * Years};

    // negating both periods must reverse their ordering, and must
    // keep undecidable comparisons undecidable
    for (Period p1 : test_values) {
        for (Period p2 : test_values) {
            std::optional<bool> positive, negative;
            try {
                positive = (p1 < p2);
            } catch (Error&) {
                ;
            }
            try {
                negative = (-p2 < -p1);
            } catch (Error&) {
                ;
            }

            if (positive != negative) {
                BOOST_ERROR("comparing " << p1 << " < " << p2 << " gives "
                            << (positive ? (*positive ? "true" : "false") : "undecidable")
                            << " but comparing " << -p2 << " < " << -p1 << " gives "
                            << (negative ? (*negative ? "true" : "false") : "undecidable"));
            }
        }
    }
}

BOOST_AUTO_TEST_CASE(testFrequencyComputation) {
    BOOST_TEST_MESSAGE("Testing computation of frequency from period...");

    // frequency -> period -> frequency == initial frequency?
    for (const Frequency f : {NoFrequency, Once, Annual, Semiannual, EveryFourthMonth, Quarterly,
                              Bimonthly, Monthly, EveryFourthWeek, Biweekly, Weekly, Daily}) {
        BOOST_TEST(Period(f).frequency() == f);
    }
    BOOST_CHECK_EXCEPTION(Period(OtherFrequency).frequency(), QuantLib::Error,
        ExpectedErrorMessage("unknown frequency"));

    // test Period(count, timeUnit).frequency()
    BOOST_TEST(Period(1, Years).frequency() == Annual);
    BOOST_TEST(Period(6, Months).frequency() == Semiannual);
    BOOST_TEST(Period(4, Months).frequency() == EveryFourthMonth);
    BOOST_TEST(Period(3, Months).frequency() == Quarterly);
    BOOST_TEST(Period(2, Months).frequency() == Bimonthly);
    BOOST_TEST(Period(1, Months).frequency() == Monthly);
    BOOST_TEST(Period(4, Weeks).frequency() == EveryFourthWeek);
    BOOST_TEST(Period(2, Weeks).frequency() == Biweekly);
    BOOST_TEST(Period(1, Weeks).frequency() == Weekly);
    BOOST_TEST(Period(1, CalendarDays).frequency() == Daily);
}

namespace {

    void checkPeriod(const Period& calculated, Integer length, TimeUnit units) {
        if (calculated.length() != length || calculated.units() != units)
            BOOST_ERROR("expected " << length << " " << units << ", got " << calculated.length()
                                    << " " << calculated.units());
    }

    template <class T>
    std::string toString(const T& t) {
        std::ostringstream out;
        out << t;
        return out.str();
    }

    void checkUndecidable(const Period& p1, const Period& p2) {
        const ExpectedErrorMessage undecidable("undecidable comparison");
        BOOST_CHECK_EXCEPTION((void)(p1 < p2), Error, undecidable);
        BOOST_CHECK_EXCEPTION((void)(p2 < p1), Error, undecidable);
        BOOST_CHECK_EXCEPTION((void)(p1 == p2), Error, undecidable);
        BOOST_CHECK_EXCEPTION((void)(p1 != p2), Error, undecidable);
    }

}

BOOST_AUTO_TEST_CASE(testCalendarDaysAlgebra) {
    BOOST_TEST_MESSAGE("Testing period algebra on calendar days...");

    checkPeriod(3 * CalendarDays + 1 * CalendarDays, 4, CalendarDays);
    checkPeriod(3 * CalendarDays - 1 * CalendarDays, 2, CalendarDays);
    checkPeriod(3 * CalendarDays + 1 * Weeks, 10, CalendarDays);
    checkPeriod(1 * Weeks + 3 * CalendarDays, 10, CalendarDays);
    checkPeriod(1 * Weeks - 1 * CalendarDays, 6, CalendarDays);
    checkPeriod(1 * Weeks / 7, 1, CalendarDays);
    checkPeriod(-(3 * CalendarDays), -3, CalendarDays);
    checkPeriod(Period(), 0, CalendarDays);

    const ExpectedErrorMessage impossible("impossible addition");
    BOOST_CHECK_EXCEPTION(1 * CalendarDays + 1 * Months, Error, impossible);
    BOOST_CHECK_EXCEPTION(1 * CalendarDays + 1 * Years, Error, impossible);
    BOOST_CHECK_EXCEPTION(1 * Months + 1 * CalendarDays, Error, impossible);
    BOOST_CHECK_EXCEPTION(1 * Years + 1 * CalendarDays, Error, impossible);
}

BOOST_AUTO_TEST_CASE(testBusinessDaysAlgebra) {
    BOOST_TEST_MESSAGE("Testing period algebra on business days...");

    checkPeriod(3 * BusinessDays + 1 * BusinessDays, 4, BusinessDays);
    checkPeriod(3 * BusinessDays - 1 * BusinessDays, 2, BusinessDays);
    checkPeriod(6 * BusinessDays / 3, 2, BusinessDays);
    checkPeriod(-(3 * BusinessDays), -3, BusinessDays);

    // null periods are neutral, whatever their unit
    checkPeriod(Period() + 2 * BusinessDays, 2, BusinessDays);
    checkPeriod(2 * BusinessDays + Period(), 2, BusinessDays);
    checkPeriod(2 * BusinessDays + 0 * Months, 2, BusinessDays);

    // the length of the sum would depend on the calendar
    const ExpectedErrorMessage impossible("impossible addition");
    for (TimeUnit u : {CalendarDays, Weeks, Months, Years}) {
        BOOST_CHECK_EXCEPTION(1 * BusinessDays + 1 * u, Error, impossible);
        BOOST_CHECK_EXCEPTION(1 * u + 1 * BusinessDays, Error, impossible);
        BOOST_CHECK_EXCEPTION(1 * u - 1 * BusinessDays, Error, impossible);
    }
}

BOOST_AUTO_TEST_CASE(testExplicitDaysComparison) {
    BOOST_TEST_MESSAGE("Testing comparison of periods in business and calendar days...");

    // calendar days and weeks can be compared exactly
    BOOST_CHECK(7 * CalendarDays == 1 * Weeks);
    BOOST_CHECK(6 * CalendarDays < 1 * Weeks);
    BOOST_CHECK(8 * CalendarDays > 1 * Weeks);
    BOOST_CHECK(27 * CalendarDays < 1 * Months);
    BOOST_CHECK(367 * CalendarDays > 1 * Years);
    checkUndecidable(30 * CalendarDays, 1 * Months);

    // n business days take at least n calendar days, and up to
    // two more for each weekend they might span
    BOOST_CHECK(5 * BusinessDays == 5 * BusinessDays);
    BOOST_CHECK(5 * BusinessDays < 6 * BusinessDays);
    BOOST_CHECK(1 * BusinessDays < 4 * CalendarDays);
    BOOST_CHECK(2 * BusinessDays > 1 * CalendarDays);
    BOOST_CHECK(4 * BusinessDays < 1 * Weeks);
    BOOST_CHECK(8 * BusinessDays > 1 * Weeks);
    BOOST_CHECK(1 * BusinessDays < 1 * Months);
    BOOST_CHECK(1 * BusinessDays != 1 * Months);
    BOOST_CHECK(32 * BusinessDays > 1 * Months);
    BOOST_CHECK(1 * BusinessDays < 1 * Years);
    BOOST_CHECK(-1 * BusinessDays > -1 * Weeks);

    // anything in between must not be decided silently
    checkUndecidable(1 * BusinessDays, 1 * CalendarDays);
    checkUndecidable(1 * BusinessDays, 3 * CalendarDays);
    checkUndecidable(-1 * BusinessDays, -1 * CalendarDays);
    for (Integer n : {5, 6, 7})
        checkUndecidable(n * BusinessDays, 1 * Weeks);
    checkUndecidable(22 * BusinessDays, 1 * Months);

    // null periods have no unit to speak of
    for (TimeUnit u : {BusinessDays, CalendarDays, Weeks, Months, Years}) {
        BOOST_CHECK(0 * u == Period());
        BOOST_CHECK(1 * u > Period());
        BOOST_CHECK(-1 * u < Period());
    }
}

BOOST_AUTO_TEST_CASE(testExplicitDaysNormalization) {
    BOOST_TEST_MESSAGE("Testing normalization of business and calendar days...");

    checkPeriod((7 * CalendarDays).normalized(), 1, Weeks);
    checkPeriod((-14 * CalendarDays).normalized(), -2, Weeks);
    checkPeriod((6 * CalendarDays).normalized(), 6, CalendarDays);

    // five or seven business days are not a week in general
    checkPeriod((5 * BusinessDays).normalized(), 5, BusinessDays);
    checkPeriod((7 * BusinessDays).normalized(), 7, BusinessDays);

    for (TimeUnit u : {BusinessDays, CalendarDays, Weeks, Months, Years})
        checkPeriod((0 * u).normalized(), 0, CalendarDays);
}

BOOST_AUTO_TEST_CASE(testExplicitDaysConversion) {
    BOOST_TEST_MESSAGE("Testing conversion of business and calendar days...");

    const auto tol = boost::test_tools::tolerance<Real>(1e-15);
    BOOST_TEST(weeks(3 * CalendarDays) == 3.0 / 7.0, tol);
    BOOST_TEST(days(3 * CalendarDays) == 3);
    BOOST_TEST(days(2 * Weeks) == 14);
    BOOST_CHECK_THROW(months(3 * CalendarDays), Error);
    BOOST_CHECK_THROW(years(3 * CalendarDays), Error);

    const ExpectedErrorMessage cannotConvert("cannot convert BusinessDays");
    BOOST_CHECK_EXCEPTION(days(3 * BusinessDays), Error, cannotConvert);
    BOOST_CHECK_EXCEPTION(weeks(3 * BusinessDays), Error, cannotConvert);
    BOOST_CHECK_EXCEPTION(months(3 * BusinessDays), Error, cannotConvert);
    BOOST_CHECK_EXCEPTION(years(3 * BusinessDays), Error, cannotConvert);
}

BOOST_AUTO_TEST_CASE(testExplicitDaysFrequency) {
    BOOST_TEST_MESSAGE("Testing frequency of business and calendar days...");

    BOOST_TEST((1 * CalendarDays).frequency() == Daily);
    BOOST_TEST((2 * CalendarDays).frequency() == OtherFrequency);
    BOOST_TEST((0 * CalendarDays).frequency() == NoFrequency);
    BOOST_TEST((0 * BusinessDays).frequency() == NoFrequency);

    // frequencies are used as the number of compounding periods in a
    // year, which is not known for business days
    const ExpectedErrorMessage noFrequency("no frequency");
    BOOST_CHECK_EXCEPTION((1 * BusinessDays).frequency(), Error, noFrequency);
    BOOST_CHECK_EXCEPTION((5 * BusinessDays).frequency(), Error, noFrequency);
}

BOOST_AUTO_TEST_CASE(testExplicitDaysFormatting) {
    BOOST_TEST_MESSAGE("Testing formatting of business and calendar days...");

    BOOST_CHECK_EQUAL(toString(BusinessDays), "BusinessDays");
    BOOST_CHECK_EQUAL(toString(CalendarDays), "CalendarDays");
    BOOST_CHECK_EQUAL(toString(2 * BusinessDays), "2BD");
    BOOST_CHECK_EQUAL(toString(2 * CalendarDays), "2CD");
    BOOST_CHECK_EQUAL(toString(io::long_period(1 * BusinessDays)), "1 business day");
    BOOST_CHECK_EQUAL(toString(io::long_period(2 * BusinessDays)), "2 business days");
    BOOST_CHECK_EQUAL(toString(io::long_period(1 * CalendarDays)), "1 calendar day");
    BOOST_CHECK_EQUAL(toString(io::long_period(2 * CalendarDays)), "2 calendar days");
}

BOOST_AUTO_TEST_CASE(testPeriodParsing) {
    BOOST_TEST_MESSAGE("Testing parsing of periods...");

    for (const char* s : {"2BD", "2bd", "2Bd", "2 BD", "+2BD"})
        checkPeriod(PeriodParser::parse(s), 2, BusinessDays);
    for (const char* s : {"2CD", "2cd", "2cD", "2 CD", "+2CD"})
        checkPeriod(PeriodParser::parse(s), 2, CalendarDays);
    checkPeriod(PeriodParser::parse("-2BD"), -2, BusinessDays);
    checkPeriod(PeriodParser::parse("3W"), 3, Weeks);
    checkPeriod(PeriodParser::parse("3 W"), 3, Weeks);
    checkPeriod(PeriodParser::parse("1Y6M"), 18, Months);
    checkPeriod(PeriodParser::parse("P1Y6M"), 18, Months);
    checkPeriod(PeriodParser::parse("1W3CD"), 10, CalendarDays);

    for (const Period& p : {5 * BusinessDays, 5 * CalendarDays, 5 * Weeks, 5 * Months, 5 * Years})
        checkPeriod(PeriodParser::parse(toString(p)), p.length(), p.units());

    BOOST_CHECK_EXCEPTION(PeriodParser::parse("1W2BD"), Error,
                          ExpectedErrorMessage("impossible addition"));

    // these used to be parsed by ignoring whatever follows the number
    for (const char* s : {"2XD", "2BBD", "2BCD", "2BW", "2CM", "2BY", "2.5D", "1-2D", "2B D"})
        BOOST_CHECK_EXCEPTION(PeriodParser::parse(s), Error,
                              ExpectedErrorMessage("unable to parse"));
}

// Days is deprecated, but must keep working until it is removed.  The
// cases below are the only ones that should use it; they can be
// removed together with it.
QL_DEPRECATED_DISABLE_WARNING

BOOST_AUTO_TEST_CASE(testLegacyDays) {
    BOOST_TEST_MESSAGE("Testing that periods in legacy days behave as before...");

    checkPeriod(3 * Days + 1 * Days, 4, Days);
    checkPeriod(3 * Days + 1 * Weeks, 10, Days);
    checkPeriod(1 * Weeks + 3 * Days, 10, Days);
    checkPeriod((6 * Days).normalized(), 6, Days);
    checkPeriod((7 * Days).normalized(), 1, Weeks);

    BOOST_CHECK(7 * Days == 1 * Weeks);
    BOOST_CHECK(5 * Days < 1 * Weeks);
    BOOST_CHECK(27 * Days < 1 * Months);
    checkUndecidable(30 * Days, 1 * Months);

    BOOST_TEST(weeks(7 * Days) == 1);
    BOOST_TEST(days(3 * Days) == 3);
    BOOST_CHECK_THROW(months(3 * Days), Error);
    BOOST_CHECK_THROW(years(3 * Days), Error);

    BOOST_TEST((1 * Days).frequency() == Daily);
    BOOST_TEST((2 * Days).frequency() == OtherFrequency);
    checkPeriod(Period(Daily), 1, Days);

    BOOST_CHECK_EQUAL(toString(Days), "Days");
    BOOST_CHECK_EQUAL(toString(2 * Days), "2D");
    BOOST_CHECK_EQUAL(toString(io::long_period(2 * Days)), "2 days");
    for (const char* s : {"2D", "2d", "2 D", "+2D", "P2D"})
        checkPeriod(PeriodParser::parse(s), 2, Days);
    checkPeriod(PeriodParser::parse("1W3D"), 10, Days);
}

BOOST_AUTO_TEST_CASE(testMixingLegacyAndExplicitDays) {
    BOOST_TEST_MESSAGE("Testing that legacy days can't be mixed with explicit ones...");

    const ExpectedErrorMessage impossible("impossible addition");
    for (TimeUnit u : {BusinessDays, CalendarDays}) {
        BOOST_CHECK_EXCEPTION(1 * Days + 1 * u, Error, impossible);
        BOOST_CHECK_EXCEPTION(1 * u + 1 * Days, Error, impossible);

        // the result depends on what days are supposed to mean...
        checkUndecidable(1 * Days, 1 * u);
        checkUndecidable(5 * Days, 5 * u);
        checkUndecidable(-1 * Days, -1 * u);

        // ...unless it's the same in both cases.
        BOOST_CHECK(1 * Days < 10 * u);
        BOOST_CHECK(1 * Days != 10 * u);
        BOOST_CHECK(10 * Days > 1 * u);
        BOOST_CHECK(0 * Days == 0 * u);
        BOOST_CHECK(1 * Days > 0 * u);
        BOOST_CHECK(91 * Days != -1 * u);
    }
}

QL_DEPRECATED_ENABLE_WARNING

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE_END()
