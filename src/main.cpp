//Autore: Marco Pastore

int main()
{
	Domain d = {-6.0, 6.0, -6.0, 6.0)
	const int Nx = 101;
	const int Ny = 101;
	
	std::function<double(double,double)> func = [](double x, double y) {
		return std::sqrt(x*x + y*y);
	};
	
	try
	{
		Mesh mesh(d, Nx, Ny, func);
		std::cout << "Triangoli generati: " << mesh.getTriangles().size() << "\n";
		std::cout << "zMin reale: " << mesh.getRealzMin() << "\n";
		std::cout << "zMax reale: " << mesh.getRealzMax() << "\n";
		
		Render r(mesh, d);
		r.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << "Errore: " << e.what() << '\n';
		return 1;
	}
	
	return 0;
}