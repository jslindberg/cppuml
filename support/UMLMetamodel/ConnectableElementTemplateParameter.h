///
/// @header UML::StructuredClassifiers::ConnectableElementTemplateParameter
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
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