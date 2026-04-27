///
/// @header UML::Interactions::MessageOccurrenceSpecification
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
///
/// @class MessageOccurrenceSpecification
///
/// @description
///
/// A MessageOccurrenceSpecification specifies the occurrence of Message events, such as sending and receiving of Signals or invoking or receiving of Operation calls. A MessageOccurrenceSpecification is a kind of MessageEnd. Messages are generated either by synchronous Operation calls or asynchronous Signal sends. They are received by the execution of corresponding AcceptEventActions.
///

#ifndef UML_INTERACTIONS_MESSAGEOCCURRENCESPECIFICATION
#define UML_INTERACTIONS_MESSAGEOCCURRENCESPECIFICATION

#include <MessageEnd.h>
#include <OccurrenceSpecification.h>
#include <InteractionsEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace Interactions
{

class MessageOccurrenceSpecification :
  public virtual MessageEnd,
  public virtual OccurrenceSpecification
{
protected:
public:
	MessageOccurrenceSpecification(void);
};

} // Interactions
} // UML

#endif // UML_INTERACTIONS_MESSAGEOCCURRENCESPECIFICATION
