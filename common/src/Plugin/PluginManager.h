//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

#ifndef	PLUGIN_MANAGER_H
#define PLUGIN_MANAGER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <DataType/HashMap.h>

#include <Plugin/Plugin.h>
#include <Plugin/PluginLoader.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
typedef struct PluginManagerType
{
	bool (*Create)();								//< Initialize plugin manager instance
	struct PluginType * (*Get)(char * Name);		//< Retreive a plugin from the manager
	struct PluginType * (*Attach)(char * Name);		//< Attach a plugin to the manager
	void (*Detach)(struct PluginType * Plugin);		//< Detach plugin from the manager
	void (*Destroy)();								//< Destroy plugin manager instance
	PluginLoaderType * (*Loader)();					//< Obtain plugin loader

	HashMap ResourceList;							//< Plugin container

} PluginManagerType;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get instance of plugin manager singleton
////////////////////////////////////////////////////////////
PluginManagerType * PluginManagerGetInstance();

#endif // PLUGIN_MANAGER_H
