///
/// @header UML::StructuredClassifiers::ConnectableElement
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
/// @class ConnectableElement
///
/// @description
///
/// ConnectableElement is an abstract metaclass representing a set of instances that play roles of a StructuredClassifier. ConnectableElements may be joined by attached Connectors and specify configurations of linked instances to be created within an instance of the containing StructuredClassifier.
///

#ifndef UML_STRUCTUREDCLASSIFIERS_CONNECTABLEELEMENT
#define UML_STRUCTUREDCLASSIFIERS_CONNECTABLEELEMENT

#include <TypedElement.h>
#include <ParameterableElement.h>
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
		class ConnectorEnd;
		class ConnectableElementTemplateParameter;
	}
}

namespace UML
{
namespace StructuredClassifiers
{

class ConnectableElement :
  public virtual UML::CommonStructure::TypedElement,
  public virtual UML::CommonStructure::ParameterableElement
{
protected:
	mutable std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>	_end;
	///
	/// @var end
	/// @description
	/// Attribute end has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A set of ConnectorEnds that attach to this ConnectableElement.
	///

	mutable std::shared_ptr<UML::StructuredClassifiers::ConnectableElementTemplateParameter>	_templateParameter;
	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has the following properties:
	///   Redefines attribute UML::CommonStructure::ParameterableElement::_templateParameter
	///
	/// The ConnectableElementTemplateParameter for this ConnectableElement parameter.
	///

public:
	ConnectableElement(void);
	///
	/// @var end
	/// @description
	/// Attribute end has the following properties:
	///   Derived - Most derived attribute accessor should be redefined to compute the value.
	///   Read Only
	///
	/// A set of ConnectorEnds that attach to this ConnectableElement.
	///
	virtual const std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>> & 	getEnd(void) const;

protected:
	virtual void	addEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> newEnd);
	virtual void	removeEnd(std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd> oldEnd);
	virtual void	clearEnd(void);
public:
	///
	/// @var templateParameter
	/// @description
	/// Attribute templateParameter has the following properties:
	///   Redefines attribute UML::CommonStructure::ParameterableElement::_templateParameter
	///
	/// The ConnectableElementTemplateParameter for this ConnectableElement parameter.
	///
	virtual std::shared_ptr<UML::StructuredClassifiers::ConnectableElementTemplateParameter> 	getTemplateParameterRedefined(void) const;

	virtual void	setTemplateParameterRedefined(std::shared_ptr<UML::StructuredClassifiers::ConnectableElementTemplateParameter> newTemplateParameter);
	virtual void	clearTemplateParameterRedefined(void);


	///
	/// @method end
	/// @return std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>
	/// @description
	///
	/// Derivation for ConnectableElement::/end : ConnectorEnd
	///
	virtual std::vector<std::shared_ptr<UML::StructuredClassifiers::ConnectorEnd>>	end(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_CONNECTABLEELEMENT
