//-----------------------------------------------------------------------------
/// @brief Une classe qui hérite de cette classe est non copiable
class DevIOIETrendNonCopiable
{
	protected:
		DevIOIETrendNonCopiable()
			{}
		~DevIOIETrendNonCopiable()
			{}
	private:
		DevIOIETrendNonCopiable(const DevIOIETrendNonCopiable &);
		const DevIOIETrendNonCopiable & operator=(const DevIOIETrendNonCopiable &);
};