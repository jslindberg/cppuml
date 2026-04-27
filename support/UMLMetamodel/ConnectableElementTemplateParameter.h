///
/// @header UML::StructuredClassifiers::ConnectableElementTemplateParameter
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
/// @class ConnectableElementTemplateParameter
///
/// @description
///
/// A ConnectableElementTemplateParameter exposes a ConnectableElement as a formal parameter for a template.
///

#ifndef UML_STRUCTUREDCLASSIFIERS_CONNECTABLEELEMENTTEMPLATEPARAMETER
#define UML_STRUCTUREDCLASSIFIERS_CONNECTABLEELEMENTTEMPLATEPARAMETER

#include <TemplateParameter.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace StructuredClassifiers
	{
		class ConnectableElement;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class ConnectableElementTemplateParameter :
  public virtual UML::CommonStructure::TemplateParameter
{
protected:
	mutable std::shared_ptr<UML::StructuredClassifiers::ConnectableElement>	_parameteredElement;
	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has the following properties:
	///   Redefines attribute UML::CommonStructure::TemplateParameter::_parameteredElement
	///
	/// The ConnectableElement for this ConnectableElementTemplateParameter.
	///

public:
	ConnectableElementTemplateParameter(void);
	///
	/// @var parameteredElement
	/// @description
	/// Attribute parameteredElement has the following properties:
	///   Redefines attribute UML::CommonStructure::TemplateParameter::_parameteredElement
	///
	/// The ConnectableElement for this ConnectableElementTemplateParameter.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> 	getParameteredElementRedefined(void) const;

	virtual void	setParameteredElementRedefined(std::shared_ptr<UML::StructuredClassifiers::ConnectableElement> newParameteredElement);
	virtual void	clearParameteredElementRedefined(void);

};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_CONNECTABLEELEMENTTEMPLATEPARAMETER
