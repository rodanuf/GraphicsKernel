#include <gtest/gtest.h>
#include <PhysicalEngine.hpp>
#include <TemperatureField.hpp>
#include <Mechanical/MechanicalModel.hpp>
#include <CylinderGenerator.hpp>

TEST(Physics, HeatingAndInsulatedDiffusion)
{
    const RodGeometry geometry{0.35, 2.0};
    const Material material({1000, 1000, 12000, 5000, 0.002, 0});
    EXPECT_DOUBLE_EQ(material.GetThermalDiffusivity(), 0.012);
    shared_ptr<const ThermalBasis> basis(new ThermalBasis(0.35, 2.0, {5, 3, 12}));
    EXPECT_NEAR(basis->GetEntry(0).normSquared, geometry.GetVolume(), 1e-12);
    PhysicalEngine engine;
    engine.AddBody(PhysicalBody(geometry, material, basis, 20));
    engine.AddBody(PhysicalBody(geometry, material, basis, 20));
    auto& body = engine.GetBody(0);
    const auto& state = body.GetThermalState();
    body.SetSurfaceHeater(900000, 0, 0.35, 0.22);
    engine.Step(3);
    const double mean = state.GetCoefficient(0);
    EXPECT_NEAR(mean, 20 + 2700000 / (body.GetMass() * 1000), 1e-10);
    const double peak = TemperatureField::Evaluate(state, 0.35, 0, 0.35);
    EXPECT_GT(peak, mean);
    body.ClearHeater();
    engine.Step(2);
    EXPECT_DOUBLE_EQ(state.GetCoefficient(0), mean);
    EXPECT_LT(TemperatureField::Evaluate(state, 0.35, 0, 0.35), peak);
    EXPECT_DOUBLE_EQ(engine.GetBody(1).GetThermalState().GetCoefficient(0), 20);
}

TEST(Physics, SymmetricSprings)
{
    shared_ptr<const ThermalBasis> basis(new ThermalBasis(0.35, 2, {1, 0, 1}));
    const Material material({1000, 1000, 12000, 5000, 0.002, 0});
    PhysicalBody body({0.35, 2}, material, basis, 20);
    const auto mesh = CylinderGenerator::Generate(0.35f, 2, 8, 3);
    MechanicalModel model(body, mesh, 8, 3);
    EXPECT_GT(model.maxStep, 0);
    for (int i = 0; i < model.points.get_length(); ++i)
    {
        const auto& point = model.points[i];
        for (unsigned j = point.first; j < point.first + point.count; ++j)
        {
            const auto& spring = model.springs[j];
            const auto& other = model.points[spring.neighbour];
            bool found = false;
            for (unsigned k = other.first; k < other.first + other.count; ++k)
            {
                const auto& reverse = model.springs[k];
                if (reverse.neighbour == unsigned(i))
                {
                    EXPECT_FLOAT_EQ(spring.stiffness, reverse.stiffness);
                    EXPECT_FLOAT_EQ(spring.length, reverse.length);
                    found = true;
                }
            }
            EXPECT_TRUE(found);
        }
    }
}
