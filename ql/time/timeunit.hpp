/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2004, 2005, 2006, 2007 Ferdinando Ametrano
 Copyright (C) 2006 Katiuscia Manzoni
 Copyright (C) 2000, 2001, 2002, 2003 RiskMap srl
 Copyright (C) 2003, 2004, 2005, 2006 StatPro Italia srl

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

/*! \file timeunit.hpp
    \brief TimeUnit enumeration
*/

#ifndef quantlib_timeunit_hpp
#define quantlib_timeunit_hpp

#include <ql/qldefines.hpp>
#include <iosfwd>

namespace QuantLib {

    //! Units used to describe time periods
    /*! \ingroup datetime */
    enum TimeUnit { /*! Business days when passed to Calendar::advance,
                        calendar days everywhere else.

                        \deprecated Use BusinessDays or CalendarDays instead.
                                    Deprecated in version 1.45.
                    */
                    Days [[deprecated("Use BusinessDays or CalendarDays instead")]],
                    Weeks,
                    Months,
                    Years,
                    Hours,
                    Minutes,
                    Seconds,
                    Milliseconds,
                    Microseconds,
                    BusinessDays, //!< days that are not holidays for a given calendar
                    CalendarDays  //!< all days, holidays included
    };

    /*! \relates TimeUnit */
    std::ostream& operator<<(std::ostream&,
                             const TimeUnit&);

    namespace detail {

        /* The library must accept Days until it is removed, because
           users might still pass it.  This constant is the only place
           allowed to name it; code that has to handle it should use the
           constant, say why, and otherwise use one of the units that
           replace it.  When Days is removed, remove the constant and
           whatever stops compiling.
        */
        QL_DEPRECATED_DISABLE_WARNING
        inline constexpr TimeUnit legacyDays = Days;
        QL_DEPRECATED_ENABLE_WARNING

        //! whether the unit is some kind of day, no matter which
        inline constexpr bool isDayUnit(TimeUnit unit) {
            return unit == BusinessDays || unit == CalendarDays || unit == legacyDays;
        }

    }

}

#endif
